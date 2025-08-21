//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/time.h>
#include <pthread.h>
#include <unistd.h>
#include <string.h>

#define MAX_THREADS 100
#define MAX_REQUESTS 10000

typedef struct {
    int id;
    int count;
} thread_data_t;

void *thread_func(void *arg) {
    int id = *(int *)arg;
    int count = 0;

    while (count < 10) {
        printf("Thread %d is running...\n", id);
        sleep(1);
        count++;
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    int i, rc;
    thread_data_t data[MAX_THREADS];

    srand(time(NULL));

    for (i = 0; i < MAX_THREADS; i++) {
        data[i].id = i;
        data[i].count = 0;

        rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc!= 0) {
            printf("Error creating thread %d\n", i);
            exit(1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}