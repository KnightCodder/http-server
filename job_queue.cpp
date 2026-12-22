#include "job_queue.h"

int job_queue::push(epoll_event job)
{
    pthread_mutex_lock(&mutex);
    while (count==QUEUE_CAPACITY and (not shutdown))
    {
        pthread_cond_wait(&not_full,&mutex);
    }
    if (shutdown)
    {
        pthread_mutex_unlock(&mutex);
        return -1;
    }
    jobs[tail]=job;
    tail=(tail+1)%QUEUE_CAPACITY;
    count++;
    pthread_cond_signal(&not_empty);
    pthread_mutex_unlock(&mutex);
    return 0;
}

int job_queue::pop(epoll_event *job)
{
    pthread_mutex_lock(&mutex);
    while (count==0 and (not shutdown))
    {
        pthread_cond_wait(&not_empty,&mutex);
    }
    if (shutdown and count==0)
    {
        pthread_mutex_unlock(&mutex);
        return 0;
    }

    *job = jobs[head];
    head = (head+1)%QUEUE_CAPACITY;
    count--;
    pthread_cond_signal(&not_full);
    pthread_mutex_unlock(&mutex);
    return 1;
}

void job_queue::shutdownQueue()
{
    pthread_mutex_lock(&mutex);
    shutdown=true;
    pthread_cond_broadcast(&not_empty);
    pthread_mutex_unlock(&mutex);
}