//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 4
#define BUFFER_SIZE 1000

char buffer[BUFFER_SIZE];
int read_pos = 0;
int write_pos = 0;
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void *producer(void *arg)
{
    char *message = (char *) arg;
    int len = strlen(message);

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < len; i++)
    {
        buffer[write_pos] = message[i];
        write_pos++;
        if (write_pos == BUFFER_SIZE)
        {
            write_pos = 0;
        }
    }
    pthread_mutex_unlock(&mutex);

    printf("Producer finished writing %s\n", message);
    return NULL;
}

void *consumer(void *arg)
{
    char *message = (char *) arg;
    int len = strlen(message);

    pthread_mutex_lock(&mutex);
    for (int i = 0; i < len; i++)
    {
        printf("%c", buffer[read_pos]);
        read_pos++;
        if (read_pos == BUFFER_SIZE)
        {
            read_pos = 0;
        }
    }
    pthread_mutex_unlock(&mutex);

    printf("Consumer finished reading %s\n", message);
    return NULL;
}

int main()
{
    pthread_t threads[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_create(&threads[i], NULL, producer, (void *) "Hello World!");
        pthread_create(&threads[i], NULL, consumer, (void *) "Hello World!");
    }

    for (int i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    return 0;
}