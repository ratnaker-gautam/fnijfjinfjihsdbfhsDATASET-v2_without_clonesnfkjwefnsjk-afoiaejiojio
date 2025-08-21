//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_THREADS 10

struct thread_data {
    int thread_id;
    int sum;
};

void *sum_thread(void *arg) {
    struct thread_data *data = arg;
    int i;

    for(i=0; i<100000; i++) {
        data->sum += i;
    }

    printf("Thread %d computed sum: %d\n", data->thread_id, data->sum);

    pthread_exit(0);
}

int main() {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];
    int i, rc;

    for(i=0; i<MAX_THREADS; i++) {
        data[i].thread_id = i;
        data[i].sum = 0;

        rc = pthread_create(&threads[i], NULL, sum_thread, &data[i]);
        if(rc) {
            printf("Error creating thread %d\n", i);
            exit(1);
        }
    }

    for(i=0; i<MAX_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if(rc) {
            printf("Error joining thread %d\n", i);
            exit(1);
        }
    }

    return 0;
}