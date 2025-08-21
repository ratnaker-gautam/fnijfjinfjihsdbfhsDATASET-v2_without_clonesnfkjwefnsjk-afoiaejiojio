//Falcon-180B DATASET v1.0 Category: Traffic Flow Simulation ; Style: decentralized
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<pthread.h>

#define MAX 10
#define RED 0
#define GREEN 1
#define YELLOW 2

int semaphore = 0;
int count = 0;
int light = GREEN;
int signal = 0;

void *trafficLight(void *arg)
{
    int i;
    for(i=0;i<5;i++)
    {
        signal = 1;
        sleep(1);
        signal = 0;
        sleep(1);
    }
    return NULL;
}

void *car(void *arg)
{
    int i;
    for(i=0;i<5;i++)
    {
        semaphore = 0;
        sleep(1);
        semaphore = 1;
        sleep(1);
    }
    return NULL;
}

int main()
{
    pthread_t thread_id[2];
    int i;
    for(i=0;i<2;i++)
    {
        switch(i)
        {
            case 0:
                pthread_create(&thread_id[i],NULL,trafficLight,NULL);
                break;
            case 1:
                pthread_create(&thread_id[i],NULL,car,NULL);
                break;
        }
    }
    for(i=0;i<2;i++)
    {
        pthread_join(thread_id[i],NULL);
    }
    return 0;
}