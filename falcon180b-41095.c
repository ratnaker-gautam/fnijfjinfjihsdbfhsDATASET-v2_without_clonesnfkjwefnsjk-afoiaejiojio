//Falcon-180B DATASET v1.0 Category: Error handling ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <string.h>

#define MAX_THREADS 10
#define STACK_SIZE 1024

typedef struct {
    int thread_id;
    char *name;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d started with name %s\n", data->thread_id, data->name);

    // Simulate some work
    int result = 0;
    for (int i = 0; i < 1000000; i++) {
        result += i;
    }

    printf("Thread %d finished with result %d\n", data->thread_id, result);
    return NULL;
}

int main() {
    pthread_t threads[MAX_THREADS];
    thread_data_t data[MAX_THREADS];

    int num_threads = 0;
    char input_buffer[64];

    while (num_threads < MAX_THREADS) {
        printf("Enter thread name (or press enter to stop): ");
        fgets(input_buffer, 64, stdin);

        if (strlen(input_buffer) > 0) {
            data[num_threads].name = strdup(input_buffer);
            data[num_threads].thread_id = num_threads + 1;

            int ret = pthread_create(&threads[num_threads], NULL, thread_function, (void *) &data[num_threads]);

            if (ret!= 0) {
                printf("Error creating thread: %s\n", strerror(errno));
            } else {
                num_threads++;
            }
        } else {
            break;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}