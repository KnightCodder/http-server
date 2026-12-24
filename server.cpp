#include <sys/socket.h>
#include <netinet/in.h>
#include <arpa/inet.h>
#include <iostream>
#include <sys/epoll.h>
#include <pthread.h>
using namespace std;

#define port 8080
#define ipaddress "192.168.0.103"
#define backlog 10
extern int init_connection(int fd);
extern void* epoll_handler(void*arg);
extern void init_signalHandler();
int epfd,fd;
pthread_t epollworker;

int main()
{
    init_signalHandler();
    fd = socket(AF_INET, SOCK_STREAM, 0);
    epfd = epoll_create1(0);

    pthread_create(&epollworker,NULL,epoll_handler,NULL);

    sockaddr_in addr;
    addr.sin_family=AF_INET;
    addr.sin_port=htons(port);
    inet_pton(AF_INET, ipaddress, &addr.sin_addr);

    if (bind(fd,(sockaddr*)&addr, sizeof(addr))==-1)
    {
        perror("bind");
        exit(1);
    }

    if (listen(fd,backlog)==-1)
    {
        perror("listen");
        exit(1);
    }


    while (1)
    {
        sockaddr_in paddr;
        socklen_t paddrlen=sizeof(paddr);
       
        int fd1 = accept4(fd,(sockaddr*)&paddr,&paddrlen,0);
        
        if (fd1<0)
        {
            perror("accept");
        }
        init_connection(fd1);
    }

    pthread_join(epollworker,NULL);
    return 0;
}