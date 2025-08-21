//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 10

struct v {
    int *a;
    int *b;
    int *c;
};

void *runner(void *param) {
    struct v *data = param;
    int id = *(int *) data->a;
    printf("Hello from thread %d!\n", id);
    return NULL;
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc, i;
    struct v data[NUM_THREADS];
    int ids[NUM_THREADS] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].a = &ids[i];
        data[i].b = NULL;
        data[i].c = NULL;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, runner, &data[i]);
        if (rc) {
            printf("Error: unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);
        if (rc) {
            printf("Error: unable to join with thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All threads have been joined!\n");

    return 0;
}