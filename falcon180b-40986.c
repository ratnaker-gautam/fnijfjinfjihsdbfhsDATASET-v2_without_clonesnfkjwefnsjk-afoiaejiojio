//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

typedef struct {
    int id;
    char name[20];
} thread_data_t;

void *runner(void *param) {
    thread_data_t *data = (thread_data_t *) param;

    printf("Thread %d (%s) running...\n", data->id, data->name);

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int rc;
    int i;

    thread_data_t data[NUM_THREADS];

    for (i = 0; i < NUM_THREADS; i++) {
        data[i].id = i + 1;
        sprintf(data[i].name, "Thread %d", i + 1);

        rc = pthread_create(&threads[i], NULL, runner, &data[i]);

        if (rc) {
            printf("Error: Unable to create thread, %d\n", rc);
            exit(-1);
        }
    }

    for (i = 0; i < NUM_THREADS; i++) {
        rc = pthread_join(threads[i], NULL);

        if (rc) {
            printf("Error: Unable to join thread, %d\n", rc);
            exit(-1);
        }
    }

    printf("All threads terminated successfully.\n");

    return 0;
}