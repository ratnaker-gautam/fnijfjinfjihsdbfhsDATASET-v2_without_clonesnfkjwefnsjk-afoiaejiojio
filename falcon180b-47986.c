//Falcon-180B DATASET v1.0 Category: Error handling ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <errno.h>
#include <string.h>
#include <unistd.h>

#define MAX_THREADS 10
#define STACK_SIZE 4096

struct thread_data {
    int thread_id;
    char *name;
};

void *thread_function(void *arg) {
    struct thread_data *data = (struct thread_data *) arg;
    printf("Thread %d started. Name: %s\n", data->thread_id, data->name);
    sleep(1);
    printf("Thread %d finished.\n", data->thread_id);
    return NULL;
}

int create_threads(int num_threads, char **names) {
    pthread_t threads[MAX_THREADS];
    struct thread_data data[MAX_THREADS];

    for (int i = 0; i < num_threads; i++) {
        data[i].thread_id = i + 1;
        data[i].name = names[i];

        if (pthread_create(&threads[i], NULL, thread_function, &data[i])!= 0) {
            fprintf(stderr, "Error creating thread %d: %s\n", i + 1, strerror(errno));
            return -1;
        }
    }

    for (int i = 0; i < num_threads; i++) {
        if (pthread_join(threads[i], NULL)!= 0) {
            fprintf(stderr, "Error joining thread %d: %s\n", i + 1, strerror(errno));
            return -1;
        }
    }

    return 0;
}

int main() {
    char *names[MAX_THREADS] = {"Thread 1", "Thread 2", "Thread 3", "Thread 4", "Thread 5"};

    int num_threads = 5;

    if (create_threads(num_threads, names)!= 0) {
        fprintf(stderr, "Error creating threads.\n");
        return 1;
    }

    return 0;
}