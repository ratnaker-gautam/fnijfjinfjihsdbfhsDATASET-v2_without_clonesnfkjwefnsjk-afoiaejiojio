//Falcon-180B DATASET v1.0 Category: Graph representation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_THREADS 5

// Define a structure for passing data to threads
typedef struct {
    int id;
    int *data;
} thread_data_t;

// Function to be executed by each thread
void *runner(void *param) {
    thread_data_t *data = param;
    int id = data->id;
    int *thread_data = data->data;

    // Do some work in the thread
    for(int i=0; i<10; i++) {
        printf("Thread %d is working on data %d\n", id, thread_data[i]);
        sleep(1);
    }

    pthread_exit(0);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int data[NUM_THREADS][10];
    int i, j, rc;
    thread_data_t thread_data[NUM_THREADS];

    // Initialize random data
    for(i=0; i<NUM_THREADS; i++) {
        for(j=0; j<10; j++) {
            data[i][j] = rand() % 100;
        }
    }

    // Create threads
    for(i=0; i<NUM_THREADS; i++) {
        thread_data[i].id = i;
        thread_data[i].data = &data[i][0];

        rc = pthread_create(&threads[i], NULL, runner, &thread_data[i]);
        if(rc) {
            printf("ERROR: return code from pthread_create() is %d\n", rc);
            exit(-1);
        }
    }

    // Join all threads
    for(i=0; i<NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}