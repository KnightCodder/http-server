#include <pthread.h>
#include <sys/epoll.h>

#define READ_JOB 0
#define WRITE_JOB 1
#define QUEUE_CAPACITY 20

class job_queue
{
    epoll_event jobs[QUEUE_CAPACITY];
    int head=0;
    int tail=0;
    int count=0;
    bool shutdown=0;

    pthread_mutex_t mutex;
    pthread_cond_t not_empty;
    pthread_cond_t not_full;
public:
    job_queue()
    {
        pthread_mutex_init(&mutex,NULL);
        pthread_cond_init(&not_empty,NULL);
        pthread_cond_init(&not_full,NULL);
    }
    ~job_queue()
    {
        pthread_mutex_destroy(&mutex);
        pthread_cond_destroy(&not_empty);
        pthread_cond_destroy(&not_full);
    }
    int push(epoll_event job);
    int pop(epoll_event *job);
    void shutdownQueue();
};

