//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: distributed
#include<stdio.h>
#include<stdlib.h>
#include<math.h>
#include<pthread.h>
#include<semaphore.h>
#include<time.h>
#define MAX_THREADS 10
#define MAX_NUMBERS 1000000
int numbers[MAX_NUMBERS];
int prime_numbers[MAX_NUMBERS];
int count=0;
sem_t mutex;
sem_t empty,full;
void* worker(void* arg)
{
    int id=*(int*)arg;
    int i;
    for(i=id*MAX_NUMBERS/MAX_THREADS;i<(id+1)*MAX_NUMBERS/MAX_THREADS;i++)
    {
        if(isPrime(numbers[i]))
        {
            sem_wait(&empty);
            sem_wait(&mutex);
            prime_numbers[count++]=numbers[i];
            sem_post(&mutex);
            sem_post(&full);
        }
    }
    pthread_exit(0);
}
void isPrime(int num)
{
    int i;
    for(i=2;i<=sqrt(num);i++)
    {
        if(num%i==0)
        {
            return 0;
        }
    }
    return 1;
}
int main()
{
    int i;
    srand(time(0));
    for(i=2;i<MAX_NUMBERS;i++)
    {
        numbers[i]=rand()%1000000;
    }
    sem_init(&mutex,0,1);
    sem_init(&empty,0,MAX_NUMBERS);
    sem_init(&full,0,0);
    pthread_t threads[MAX_THREADS];
    int ids[MAX_THREADS];
    for(i=0;i<MAX_THREADS;i++)
    {
        ids[i]=i;
        pthread_create(&threads[i],NULL,worker,(void*)&ids[i]);
    }
    for(i=0;i<MAX_THREADS;i++)
    {
        pthread_join(threads[i],NULL);
    }
    printf("Prime numbers:\n");
    for(i=0;i<count;i++)
    {
        printf("%d ",prime_numbers[i]);
    }
    return 0;
}