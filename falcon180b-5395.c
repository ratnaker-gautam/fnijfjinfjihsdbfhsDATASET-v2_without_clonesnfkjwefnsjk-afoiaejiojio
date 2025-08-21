//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>

#define MAX_THREADS 10
#define THREAD_STACK_SIZE 1024

typedef struct {
    int thread_id;
    pthread_t thread;
} Thread;

void *thread_func(void *param)
{
    Thread *thread = (Thread *) param;
    int thread_id = thread->thread_id;

    while (1) {
        printf("Thread %d is running...\n", thread_id);
        sleep(1);
    }

    return NULL;
}

int main()
{
    pthread_t threads[MAX_THREADS];
    Thread thread_data[MAX_THREADS];

    int i;
    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].thread_id = i;
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    printf("RAM usage monitoring program started.\n");

    while (1) {
        printf("\nCurrent RAM usage: %d bytes\n", get_ram_usage());
        sleep(5);
    }

    return 0;
}

int get_ram_usage()
{
    FILE *fp;
    char buffer[1024];
    int ram_usage = 0;

    fp = fopen("/proc/meminfo", "r");
    if (fp == NULL) {
        printf("Error: Unable to open /proc/meminfo.\n");
        return -1;
    }

    while (fgets(buffer, sizeof(buffer), fp)!= NULL) {
        if (strstr(buffer, "MemTotal")!= NULL) {
            char *ptr = strchr(buffer, ':');
            if (ptr!= NULL) {
                ptr++;
                ram_usage = atoi(ptr) * 1024;
                break;
            }
        }
    }

    fclose(fp);
    return ram_usage;
}