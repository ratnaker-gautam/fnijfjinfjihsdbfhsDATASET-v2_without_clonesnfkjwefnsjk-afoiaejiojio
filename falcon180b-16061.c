//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/time.h>
#include <pthread.h>

#define MAX_THREADS 10
#define MAX_MEM 10000000 // 10 MB
#define INTERVAL 5 // seconds

struct thread_data {
    int id;
    int *mem;
};

void *thread_func(void *arg) {
    struct thread_data *data = (struct thread_data*) arg;
    int id = data->id;
    int *mem = data->mem;

    int size = 0;
    while (1) {
        if (size == 0) {
            memset(mem, 0, MAX_MEM);
            size = MAX_MEM;
        }
        sleep(INTERVAL);
        printf("Thread %d allocated %d bytes\n", id, size);
    }

    return NULL;
}

int main() {
    int i, j;
    pthread_t threads[MAX_THREADS];
    int mem[MAX_MEM];
    struct thread_data data[MAX_THREADS];

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i + 1;
        data[i].mem = &mem[i * MAX_MEM / MAX_THREADS];
    }

    for (i = 0; i < MAX_THREADS; i++) {
        if (pthread_create(&threads[i], NULL, thread_func, &data[i])!= 0) {
            printf("Error creating thread %d\n", i + 1);
            exit(1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            printf("Error joining thread %d\n", i + 1);
            exit(1);
        }
    }

    return 0;
}