//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

// Forward declaration of the thread function
void *thread_func(void *arg);

// The thread data structure
typedef struct thread_data {
    int id;
    int sleep_time;
} thread_data_t;

// The main function
int main(int argc, char **argv) {
    pthread_t threads[10];
    thread_data_t thread_data[10];
    int i;

    // Initialize the thread data
    for (i = 0; i < 10; i++) {
        thread_data[i].id = i + 1;
        thread_data[i].sleep_time = rand() % 5;
    }

    // Create the threads
    for (i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, thread_func, &thread_data[i]);
    }

    // Join the threads
    for (i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}

// The thread function
void *thread_func(void *arg) {
    thread_data_t *data = arg;
    int id = data->id;
    int sleep_time = data->sleep_time;

    printf("Thread %d started\n", id);
    sleep(sleep_time);
    printf("Thread %d finished\n", id);

    return NULL;
}