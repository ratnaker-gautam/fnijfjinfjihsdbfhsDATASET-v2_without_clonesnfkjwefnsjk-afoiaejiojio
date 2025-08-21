//Falcon-180B DATASET v1.0 Category: Prime Number Generator ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define MAX_NUM 1000000

int primes[MAX_NUM];
int count = 0;

void *thread_func(void *param)
{
    int id = *(int *)param;
    int start = id * (MAX_NUM / NUM_THREADS);
    int end = (id + 1) * (MAX_NUM / NUM_THREADS) - 1;

    for (int i = start; i <= end; i++)
    {
        if (primes[i] == 0)
        {
            for (int j = i * i; j <= MAX_NUM; j += i)
            {
                primes[j] = 1;
            }
        }
    }

    return NULL;
}

int main()
{
    srand(time(NULL));

    for (int i = 2; i <= MAX_NUM; i++)
    {
        primes[i] = rand() % 2;
    }

    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, thread_func, (void *)i);
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    int num;

    while (count < MAX_NUM)
    {
        num = rand() % MAX_NUM;
        if (primes[num] == 0)
        {
            printf("%d\n", num);
            count++;
        }
    }

    return 0;
}