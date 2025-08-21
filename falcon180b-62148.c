//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 5
#define STACK_SIZE 1024

struct thread_data {
    int id;
    int count;
};

void *thread_function(void *data) {
    struct thread_data *tdata = (struct thread_data *) data;
    int count = 0;

    while (count < 10) {
        printf("Thread %d: %d\n", tdata->id, count);
        count++;
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    int i;
    struct thread_data tdata[NUM_THREADS];

    srand(time(NULL));

    for (i = 0; i < NUM_THREADS; i++) {
        tdata[i].id = i + 1;
        tdata[i].count = 0;
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_create(&threads[i], NULL, thread_function, (void *)&tdata[i]);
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

    printf("All threads have been joined\n");

    return 0;
}