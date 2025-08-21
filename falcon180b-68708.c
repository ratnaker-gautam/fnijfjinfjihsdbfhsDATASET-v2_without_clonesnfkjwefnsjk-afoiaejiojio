//Falcon-180B DATASET v1.0 Category: Performance-Critical Component ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <pthread.h>

#define NUM_THREADS 4
#define NUM_ELEMENTS 1000000
#define MAX_STRING_LEN 100

typedef struct {
    char *name;
    int id;
} thread_data_t;

void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    int i;

    for (i = 0; i < NUM_ELEMENTS; i++) {
        sprintf(data->name, "Thread %d element %d", data->id, i);
        printf("%s\n", data->name);
    }

    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t data[NUM_THREADS];
    int i;

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].name = (char *) malloc(MAX_STRING_LEN);
        data[i].id = i;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, (void *) &data[i]);
    }

    for (i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}