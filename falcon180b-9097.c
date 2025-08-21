//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10
#define STACK_SIZE 1024

typedef struct {
    pthread_t thread_id;
    int thread_num;
    void *(*start_routine)(void *arg);
    void *arg;
} thread_data_t;

int thread_create(thread_data_t *thread_data, int num_threads) {
    int rc;
    pthread_attr_t attr;

    rc = pthread_attr_init(&attr);
    if (rc!= 0) {
        printf("Error: unable to init thread attributes, %d\n", rc);
        exit(1);
    }

    rc = pthread_attr_setstacksize(&attr, STACK_SIZE);
    if (rc!= 0) {
        printf("Error: unable to set stack size, %d\n", rc);
        exit(1);
    }

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_num = i;
        rc = pthread_create(&thread_data[i].thread_id, &attr,
                             thread_data[i].start_routine, thread_data[i].arg);
        if (rc!= 0) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(1);
        }
    }

    rc = pthread_attr_destroy(&attr);
    if (rc!= 0) {
        printf("Error: unable to destroy thread attributes, %d\n", rc);
        exit(1);
    }

    return 0;
}

void *print_thread_num(void *arg) {
    int thread_num = *(int *) arg;

    printf("Hello from thread %d\n", thread_num);

    return NULL;
}

int main() {
    thread_data_t thread_data[MAX_THREADS];
    int num_threads = 5;

    for (int i = 0; i < num_threads; i++) {
        thread_data[i].thread_num = i;
        thread_data[i].start_routine = print_thread_num;
        thread_data[i].arg = &i;
    }

    thread_create(thread_data, num_threads);

    for (int i = 0; i < num_threads; i++) {
        pthread_join(thread_data[i].thread_id, NULL);
    }

    return 0;
}