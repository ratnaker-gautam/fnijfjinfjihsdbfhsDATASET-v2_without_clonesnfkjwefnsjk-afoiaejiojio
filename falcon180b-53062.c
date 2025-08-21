//Falcon-180B DATASET v1.0 Category: Unit converter ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>

#define NUM_THREADS 5
#define MAX_VALUE 1000000

struct v {
    double value;
    int thread_id;
};

void *runner(void *param);

int main(int argc, char **argv) {
    pthread_t threads[NUM_THREADS];
    struct v shared_data[MAX_VALUE];
    int i, rc;

    for (i = 0; i < NUM_THREADS; i++) {
        shared_data[i].value = i * 1000000;
        shared_data[i].thread_id = i;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, runner, &shared_data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

void *runner(void *param) {
    struct v *data = param;
    double result;

    printf("Thread %d processing value %f\n", data->thread_id, data->value);

    result = data->value * 1.60934; // Convert to kilometers

    printf("Thread %d processed value %f -> %f kilometers\n", data->thread_id, data->value, result);

    return NULL;
}