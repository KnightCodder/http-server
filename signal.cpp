#include <signal.h>
#include "definition.h"
#include <pthread.h>
#include <stdlib.h>

extern pthread_t worker[NUM_WORKERS];
extern int epfd,fd;
extern pthread_t epollworker;


void handler(int sig)
{
    if (sig==SIGTERM or sig==SIGINT)
    {
        // close(fd);
        // close(epfd);
        exit(0);
    }
}

void init_signalHandler()
{
    struct sigaction sa={0};
    sa.sa_handler=handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags=0;

    // sigaction(SIGINT,&sa,0);
    // sigaction(SIGTERM,&sa,0);
}