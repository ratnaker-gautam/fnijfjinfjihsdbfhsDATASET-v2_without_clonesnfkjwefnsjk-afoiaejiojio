//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>

#define MAX_NUM_THREADS 100
#define NUM_OPERATIONS 1000000
#define NUM_THREADS 4

typedef struct {
    int id;
    int sum;
} thread_data_t;

void *thread_func(void *arg) {
    int i, num_operations = NUM_OPERATIONS / NUM_THREADS;
    int sum = 0;
    thread_data_t *data = (thread_data_t *) arg;

    for (i = 0; i < num_operations; i++) {
        sum += i;
    }

    data->sum = sum;

    return NULL;
}

int main() {
    pthread_t threads[MAX_NUM_THREADS];
    thread_data_t data[MAX_NUM_THREADS];
    int i, rc;

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        data[i].sum = 0;
        rc = pthread_create(&threads[i], NULL, thread_func, &data[i]);
        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: Unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("Total sum: %d\n", data[0].sum + data[1].sum + data[2].sum + data[3].sum);

    return 0;
}