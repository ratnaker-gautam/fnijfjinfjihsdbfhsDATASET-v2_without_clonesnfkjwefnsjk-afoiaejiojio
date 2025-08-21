//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Struct to hold data for each thread
typedef struct {
    int id;
    void *(*func)(void *);
    void *arg;
} thread_data_t;

// Function to be executed by each thread
void *thread_func(void *arg) {
    thread_data_t *data = (thread_data_t *) arg;
    printf("Thread %d started\n", data->id);
    data->func(data->arg);
    printf("Thread %d finished\n", data->id);
    return NULL;
}

// Function to create and start threads
void create_threads(int num_threads, void *(*func)(void *), void *arg) {
    pthread_t threads[num_threads];
    thread_data_t data[num_threads];

    // Initialize thread data
    for (int i = 0; i < num_threads; i++) {
        data[i].id = i + 1;
        data[i].func = func;
        data[i].arg = arg;
    }

    // Create and start threads
    for (int i = 0; i < num_threads; i++) {
        pthread_create(&threads[i], NULL, thread_func, &data[i]);
    }

    // Join threads
    for (int i = 0; i < num_threads; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    int num_threads = 5;
    void *result = NULL;

    // Function to be executed by each thread
    void *sum_func(void *arg) {
        int *numbers = (int *) arg;
        int sum = 0;

        for (int i = 0; i < 10; i++) {
            sum += numbers[i];
        }

        return (void *) sum;
    }

    // Create and start threads
    create_threads(num_threads, sum_func, (void *) &result);

    // Print result
    printf("Result: %d\n", *(int *) result);

    return 0;
}