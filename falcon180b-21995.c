//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

struct thread_data {
    int thread_id;
    int sum;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    int i;

    for(i = 1; i <= 10; i++) {
        data->sum += i;
    }

    printf("Thread %d completed with sum = %d\n", data->thread_id, data->sum);

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int i, rc;
    struct thread_data data[NUM_THREADS];

    for(i = 0; i < NUM_THREADS; i++) {
        data[i].thread_id = i + 1;
        data[i].sum = 0;
    }

    for(i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *)&data[i]);
        if(rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for(i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if(rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    return 0;
}