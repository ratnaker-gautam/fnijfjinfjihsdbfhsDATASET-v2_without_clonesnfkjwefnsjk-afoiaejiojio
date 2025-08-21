//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_THREADS 4
#define NUM_ITERATIONS 100000000

typedef struct {
    int id;
    int count;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int count = 0;

    for (int i = 0; i < NUM_ITERATIONS; i++) {
        count++;
    }

    data->count = count;

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];

    for (int i = 0; i < NUM_THREADS; i++) {
        data[i].id = i;
        data[i].count = 0;

        int ret = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (ret!= 0) {
            printf("Error: unable to create thread, %d\n", ret);
            exit(-1);
        }
    }

    for (int i = 0; i < NUM_THREADS; i++) {
        int ret = pthread_join(threads[i], NULL);
        if (ret!= 0) {
            printf("Error: unable to join thread, %d\n", ret);
            exit(-1);
        }
    }

    printf("Total count: %d\n", data[0].count);

    return 0;
}