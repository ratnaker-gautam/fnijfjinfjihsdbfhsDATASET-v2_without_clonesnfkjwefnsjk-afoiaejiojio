//Falcon-180B DATASET v1.0 Category: Ebook reader ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5
#define BUFFER_SIZE 1024

char buffer[NUM_THREADS][BUFFER_SIZE];
int read_count[NUM_THREADS] = {0};

void *thread_func(void *arg)
{
    int thread_id = *(int *) arg;
    FILE *fp = fopen("ebook.txt", "r");
    char ch;

    if (fp == NULL)
    {
        printf("Error opening file\n");
        exit(0);
    }

    while ((ch = fgetc(fp))!= EOF)
    {
        buffer[thread_id][read_count[thread_id]++] = ch;
    }

    fclose(fp);
    pthread_exit(0);
}

int main(int argc, char *argv[])
{
    pthread_t threads[NUM_THREADS];
    int i, thread_id;

    for (i = 0; i < NUM_THREADS; i++)
    {
        thread_id = i;
        pthread_create(&threads[i], NULL, thread_func, (void *)&thread_id);
    }

    for (i = 0; i < NUM_THREADS; i++)
    {
        pthread_join(threads[i], NULL);
    }

    printf("Ebook contents:\n");
    for (i = 0; i < NUM_THREADS; i++)
    {
        printf("Thread %d read: %s\n", i, buffer[i]);
    }

    return 0;
}