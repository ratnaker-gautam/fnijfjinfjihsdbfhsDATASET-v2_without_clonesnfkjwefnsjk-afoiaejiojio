//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_THREADS 10
#define MAX_DATA_SIZE 1024

typedef struct {
    int id;
    char data[MAX_DATA_SIZE];
} thread_data_t;

pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

void* thread_function(void* arg) {
    thread_data_t* data = (thread_data_t*) arg;
    printf("Thread %d: %s\n", data->id, data->data);
    pthread_exit(0);
}

int main() {
    int num_threads = 0;
    char input[MAX_DATA_SIZE];
    thread_data_t threads[MAX_THREADS];

    while (1) {
        printf("Enter thread data (or 'done' to finish):\n");
        fgets(input, MAX_DATA_SIZE, stdin);

        if (strcmp(input, "done") == 0) {
            break;
        }

        threads[num_threads].id = num_threads + 1;
        strncpy(threads[num_threads].data, input, MAX_DATA_SIZE - 1);
        num_threads++;
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_t thread;
        int rc = pthread_create(&thread, NULL, thread_function, (void*) &threads[i]);

        if (rc) {
            printf("Error creating thread %d\n", i + 1);
            exit(1);
        }
    }

    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i].id, NULL);
    }

    return 0;
}