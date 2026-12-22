#include <unordered_map>
#include <sys/epoll.h>
#include "connection.h"
#include "job_queue.h"
using namespace std;

unordered_map<int,Connection> ConnectionTable;
job_queue jq;

extern int epfd;

#define MAX_EVENTS 10
#define NUM_WORKERS 10

int init_connection(int fd)
{
    epoll_event ev;
    ev.events=EPOLLIN;
    ev.data.fd=fd;
    if (epoll_ctl(epfd,EPOLL_CTL_ADD,fd,&ev)==-1)return -1;
    ConnectionTable[fd].readData.push_back("");
    return 0;
}

void *event_handler(void *arg)
{
    epoll_event job;
    while (jq.pop(&job))
    {
        if (job.events==EPOLLIN)
        {
            
        }
    }
}

void epoll_handler()
{
    pthread_t worker[NUM_WORKERS];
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
            if (jq.push(events[i])==-1)
            {
                f=false;
                break;
            } 
        }    
    }
    for (int i = 0; i < NUM_WORKERS; i++)
    {
        pthread_join(worker[i],NULL);
    }
}
