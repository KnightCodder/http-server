#include <unordered_map>
#include <sys/epoll.h>
#include "connection.h"
#include "job_queue.h"
#include <sys/socket.h>
#include <iostream>
#include "definition.h"
#include <sys/eventfd.h>
using namespace std;

unordered_map<int,Connection> ConnectionTable;
job_queue jq;

extern int epfd;
extern void parseHeader(string*data,Request*req);
extern void requestHandler(int fd, Request*req);
int shutdown_fd;

int init_connection(int fd)
{
    // cout << "trying to establish connection with fd : " << fd << endl;
    epoll_event ev;
    ev.events=EPOLLIN | EPOLLET | EPOLLONESHOT;
    ev.data.fd=fd;
    if (epoll_ctl(epfd,EPOLL_CTL_ADD,fd,&ev)==-1)return -1;
    ConnectionTable[fd].readData="";
    cout << "established connection with fd : " << fd << endl;
    return 0;
}

void *event_handler(void *arg)
{
    // cout << "i am working" << endl;
    epoll_event job;
    while (jq.pop(&job))
    {
        if (job.events & EPOLLIN)
        {
            char buff[1024];
            while(1)
            {
                int n=recv(job.data.fd,buff,sizeof(buff),0);
                // cout <<"hello " << n <<endl;
                if (n>0)
                {
                    string *str=&(ConnectionTable[job.data.fd].readData);
                    Request* req=&ConnectionTable[job.data.fd].request;
                    for (int i = 0; i < n; i++)
                    {
                        if (ConnectionTable[job.data.fd].readState==ReadHeader)
                        {
                            str->push_back(buff[i]);
                            int m=str->size();
                            if (m>=4)
                            {
                                if ((*str)[m-1]=='\n' and (*str)[m-2]=='\r' and (*str)[m-3]=='\n' and (*str)[m-4]=='\r')
                                {
                                    parseHeader(str,req);
                                    str->clear();
                                    if (req->contentLength>0)
                                    {
                                        ConnectionTable[job.data.fd].readState=ReadBody;
                                    }
                                    else
                                    {
                                        requestHandler(job.data.fd,req);
                                        req->clear();
                                    }
                                }
                            }
                        }
                        else
                        {
                            req->body.push_back(buff[i]);
                            if (req->body.size() == req->contentLength)
                            {
                                ConnectionTable[job.data.fd].readState=ReadHeader;
                                requestHandler(job.data.fd,req);
                                req->clear();
                            }
                        }
                    }
                }
                else if (n==0)
                {
                    ConnectionTable[job.data.fd].readClosed=true;
                    break;
                }
                else
                {
                    if (errno==EAGAIN or errno==EWOULDBLOCK)
                    {
                        break;
                    }
                    else if (errno==EINTR) continue;
                    else
                    {
                        // need to handle ECONNRESET
                        perror("recv");
                        break;
                    }
                }
            }
        }
        if (ConnectionTable[job.data.fd].readClosed)
        {
            epoll_ctl(epfd,EPOLL_CTL_DEL,job.data.fd,NULL);
        }
        else
        {
            epoll_event ev;
            ev.events=EPOLLIN | EPOLLET | EPOLLONESHOT;
            ev.data.fd=job.data.fd;
            epoll_ctl(epfd,EPOLL_CTL_MOD,job.data.fd,&ev);
        }
    }
    return NULL;
}

pthread_t worker[NUM_WORKERS];
void* epoll_handler(void*arg)
{
    eventfd(0,EFD_NONBLOCK);
    epoll_event ev{};
    ev.events=EPOLLIN;
    ev.data.fd=shutdown_fd;
    epoll_ctl(epfd,EPOLL_CTL_ADD,shutdown_fd,&ev);
    for (int i = 0; i < NUM_WORKERS; i++)
    {
        pthread_create(worker+i,NULL,event_handler,NULL);
    }
    epoll_event events[MAX_EVENTS];
    bool f=true;
    while (f)
    {
        int n=epoll_wait(epfd,events,MAX_EVENTS,-1);
        for (int i = 0; i < n; i++)
        {
            if (events[i].data.fd==shutdown_fd)
            {
                f=false;
                break;
            }
            if (jq.push(events[i])==-1)
            {
                f=false;
                break;
            } 
        }    
    }
    jq.shutdownQueue();
    for (int i = 0; i < NUM_WORKERS; i++)
    {
        pthread_join(worker[i],NULL);
    }
    return NULL;
}
