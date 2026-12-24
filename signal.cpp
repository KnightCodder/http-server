#include <signal.h>
#include "definition.h"
#include <iostream>

extern pthread_t worker[NUM_WORKERS];
extern int shutdown_fd;;
extern pthread_t epollworker;

volatile sig_atomic_t serverShutdown=0;

void handler(int sig)
{
    serverShutdown=1;
    u_int64_t x=1;
    write(shutdown_fd,&x,sizeof(x));
}

void init_signalHandler()
{
    struct sigaction sa={0};
    sa.sa_handler=handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags=0;

    sigaction(SIGINT,&sa,0);
    sigaction(SIGTERM,&sa,0);
}