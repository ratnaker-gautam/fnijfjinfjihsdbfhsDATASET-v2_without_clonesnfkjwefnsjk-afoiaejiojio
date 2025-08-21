//Falcon-180B DATASET v1.0 Category: Educational ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>

#define MAX_THREADS 10
#define BUFFER_SIZE 100

pthread_mutex_t lock = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t not_full = PTHREAD_COND_INITIALIZER;
pthread_cond_t not_empty = PTHREAD_COND_INITIALIZER;

char buffer[BUFFER_SIZE];
int in = 0, out = 0;
int count = 0;

void *producer(void *arg)
{
    char *data = "ABCDEFGHIJKLMNOPQRSTUVWXYZ";
    int i = 0;

    while (1)
    {
        pthread_mutex_lock(&lock);
        while (count == BUFFER_SIZE)
        {
            printf("Buffer is full. Producer is waiting...\n");
            pthread_cond_wait(&not_empty, &lock);
        }

        printf("Produced %c. Buffer count: %d\n", data[i], count);
        buffer[in] = data[i];
        in = (in + 1) % BUFFER_SIZE;
        count++;

        pthread_cond_signal(&not_full);
        pthread_mutex_unlock(&lock);

        usleep(100000);
        i = (i + 1) % strlen(data);
    }
}

void *consumer(void *arg)
{
    char ch;
    int i = 0;

    while (1)
    {
        pthread_mutex_lock(&lock);
        while (count == 0)
        {
            printf("Buffer is empty. Consumer is waiting...\n");
            pthread_cond_wait(&not_full, &lock);
        }

        ch = buffer[out];
        printf("Consumed %c. Buffer count: %d\n", ch, count);
        out = (out + 1) % BUFFER_SIZE;
        count--;

        pthread_cond_signal(&not_empty);
        pthread_mutex_unlock(&lock);

        usleep(100000);
        i = (i + 1) % strlen("ABCDEFGHIJKLMNOPQRSTUVWXYZ");
    }
}

int main()
{
    pthread_t thread_id[MAX_THREADS];
    int i;

    for (i = 0; i < MAX_THREADS; i++)
    {
        pthread_create(&thread_id[i], NULL, (void *)producer, NULL);
    }

    for (i = 0; i < MAX_THREADS; i++)
    {
        pthread_join(thread_id[i], NULL);
    }

    return 0;
}