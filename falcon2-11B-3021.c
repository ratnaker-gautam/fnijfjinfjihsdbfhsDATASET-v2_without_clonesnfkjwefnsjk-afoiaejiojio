//Falcon2-11B DATASET v1.0 Category: Threading Library Implementation ; Style: immersive
#include <pthread.h>
#include <stdio.h>

#define NUM_THREADS 4

void* thread_function(void* arg)
{
    int thread_id = (int)arg;
    printf("Thread %d started\n", thread_id);

    // Simulating some work
    for (int i = 0; i < 10000; i++)
    {
        int sum = 0;
        for (int j = 0; j < 1000; j++)
        {
            sum += j;
        }
    }

    printf("Thread %d finished\n", thread_id);
    return NULL;
}

int main()
{
    pthread_t threads[NUM_THREADS];

    int result = pthread_create(&threads[0], NULL, thread_function, &threads[0]);
    if (result!= 0)
    {
        perror("pthread_create");
        return 1;
    }

    result = pthread_create(&threads[1], NULL, thread_function, &threads[1]);
    if (result!= 0)
    {
        perror("pthread_create");
        return 1;
    }

    result = pthread_create(&threads[2], NULL, thread_function, &threads[2]);
    if (result!= 0)
    {
        perror("pthread_create");
        return 1;
    }

    result = pthread_create(&threads[3], NULL, thread_function, &threads[3]);
    if (result!= 0)
    {
        perror("pthread_create");
        return 1;
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("All threads finished\n");

    return 0;
}