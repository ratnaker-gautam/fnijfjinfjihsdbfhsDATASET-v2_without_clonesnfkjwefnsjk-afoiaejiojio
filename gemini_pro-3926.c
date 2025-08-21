//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multi-threaded
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define NUM_THREADS 4
#define NUM_TASKS 10

typedef struct {
    int id;
    int burst_time;
    int arrival_time;
    int remaining_time;
} task_t;

pthread_mutex_t mutex;
pthread_cond_t cond;
int num_tasks_completed = 0;

void *thread_function(void *arg) {
    task_t *task = (task_t *)arg;

    pthread_mutex_lock(&mutex);
    while (task->arrival_time > num_tasks_completed) {
        pthread_cond_wait(&cond, &mutex);
    }
    pthread_mutex_unlock(&mutex);

    task->remaining_time = task->burst_time;

    while (task->remaining_time > 0) {
        // Simulate the execution of the task
        sleep(1);
        task->remaining_time--;
    }

    pthread_mutex_lock(&mutex);
    num_tasks_completed++;
    pthread_cond_broadcast(&cond);
    pthread_mutex_unlock(&mutex);

    return NULL;
}

int main(int argc, char **argv) {
    // Initialize the mutex and condition variable
    pthread_mutex_init(&mutex, NULL);
    pthread_cond_init(&cond, NULL);

    // Create the tasks
    task_t tasks[NUM_TASKS];
    for (int i = 0; i < NUM_TASKS; i++) {
        tasks[i].id = i;
        tasks[i].burst_time = rand() % 10 + 1;
        tasks[i].arrival_time = rand() % 10;
        tasks[i].remaining_time = tasks[i].burst_time;
    }

    // Create the threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_function, &tasks[i]);
    }

    // Wait for the threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy the mutex and condition variable
    pthread_mutex_destroy(&mutex);
    pthread_cond_destroy(&cond);

    return 0;
}