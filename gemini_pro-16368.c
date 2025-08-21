//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define NUM_THREADS 4

// Task structure
struct task {
    int id;
    int sleep_time;
};

// Thread function
void *thread_fn(void *arg) {
    struct task *task = (struct task *)arg;

    // Sleep for a random amount of time
    srand(time(NULL));
    int sleep_time = rand() % 10;
    sleep(sleep_time);

    // Print the task's ID and sleep time
    printf("Task %d slept for %d seconds\n", task->id, sleep_time);

    return NULL;
}

int main() {
    // Create a thread pool
    pthread_t threads[NUM_THREADS];

    // Create a task queue
    struct task tasks[NUM_THREADS];

    // Initialize the task queue
    for (int i = 0; i < NUM_THREADS; i++) {
        tasks[i].id = i;
        tasks[i].sleep_time = rand() % 10;
    }

    // Create the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_fn, &tasks[i]);
    }

    // Join the threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}