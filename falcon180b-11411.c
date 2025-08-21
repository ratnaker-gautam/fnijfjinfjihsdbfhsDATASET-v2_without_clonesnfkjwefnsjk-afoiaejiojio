//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <pthread.h>
#include <time.h>
#include <math.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <sys/wait.h>

#define NUM_THREADS 2

int thread_id[NUM_THREADS];
int thread_count = 0;
pthread_t threads[NUM_THREADS];

void *thread_function(void *arg)
{
    int id = *(int *) arg;
    thread_id[id] = id;
    thread_count++;
    printf("Thread %d started\n", id);
    while(1)
    {
        usleep(100000);
        printf("Thread %d is running\n", id);
    }
    return NULL;
}

int main()
{
    int i, j, status;
    pthread_attr_t attr;
    struct rusage usage;

    printf("CPU Usage Monitor\n");

    for(i=0; i<NUM_THREADS; i++)
    {
        thread_id[i] = -1;
    }

    pthread_attr_init(&attr);
    pthread_attr_setdetachstate(&attr, PTHREAD_CREATE_JOINABLE);

    for(i=0; i<NUM_THREADS; i++)
    {
        status = pthread_create(&threads[i], &attr, thread_function, (void *)&i);
        if(status!= 0)
        {
            printf("Error creating thread\n");
            exit(1);
        }
    }

    for(i=0; i<NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("All threads have been joined\n");

    while(1)
    {
        getrusage(RUSAGE_SELF, &usage);
        printf("CPU usage: %ld%%\n", usage.ru_maxrss*100/usage.ru_ixrss);
        sleep(1);
    }

    return 0;
}