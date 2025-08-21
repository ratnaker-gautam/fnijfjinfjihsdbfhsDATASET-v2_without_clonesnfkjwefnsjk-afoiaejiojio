//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <unistd.h>

#define MAX_THREADS 10
#define STACK_SIZE 1024

typedef struct {
    pthread_t thread_id;
    int thread_num;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *thread_data = (thread_data_t *) arg;
    int thread_num = thread_data->thread_num;

    printf("Thread %d started.\n", thread_num);
    sleep(1);
    printf("Thread %d finished.\n", thread_num);

    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t thread_data[MAX_THREADS];
    int i, ret;

    for (i = 0; i < MAX_THREADS; i++) {
        thread_data[i].thread_num = i + 1;
        ret = pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
        if (ret!= 0) {
            printf("Error creating thread %d: %s\n", i + 1, strerror(errno));
            exit(1);
        }
    }

    for (i = 0; i < MAX_THREADS; i++) {
        ret = pthread_join(threads[i], NULL);
        if (ret!= 0) {
            printf("Error joining thread %d: %s\n", i + 1, strerror(errno));
            exit(1);
        }
    }

    printf("All threads finished.\n");

    return 0;
}