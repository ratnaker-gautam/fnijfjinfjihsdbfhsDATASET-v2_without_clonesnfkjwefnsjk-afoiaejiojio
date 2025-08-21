//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>
#include <semaphore.h>

#define NUM_THREADS 5
#define NUM_TASKS 10

// Mutex to protect shared data
pthread_mutex_t mutex;

// Semaphore to signal when a task is completed
sem_t task_completed;

// Task struct
typedef struct task {
    int id;
    int duration;
} task_t;

// Task queue
task_t task_queue[NUM_TASKS];

// Thread function
void *thread_func(void *arg) {
    while (1) {
        // Acquire mutex
        pthread_mutex_lock(&mutex);

        // Check if there are any tasks in the queue
        if (task_queue[0].id == -1) {
            // No tasks in the queue, release mutex and wait for a signal
            pthread_mutex_unlock(&mutex);
            sem_wait(&task_completed);
            continue;
        }

        // Get the next task from the queue
        task_t task = task_queue[0];

        // Remove the task from the queue
        for (int i = 0; i < NUM_TASKS - 1; i++) {
            task_queue[i] = task_queue[i + 1];
        }
        task_queue[NUM_TASKS - 1].id = -1;

        // Release mutex
        pthread_mutex_unlock(&mutex);

        // Perform the task
        printf("Thread %ld performing task %d for %d seconds\n", pthread_self(), task.id, task.duration);
        sleep(task.duration);

        // Signal that the task is completed
        sem_post(&task_completed);
    }

    return NULL;
}

int main() {
    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize semaphore
    sem_init(&task_completed, 0, 0);

    // Initialize task queue
    for (int i = 0; i < NUM_TASKS; i++) {
        task_queue[i].id = -1;
    }

    // Create threads
    pthread_t threads[NUM_THREADS];
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_create(&threads[i], NULL, thread_func, NULL);
    }

    // Generate random tasks
    srand(time(NULL));
    for (int i = 0; i < NUM_TASKS; i++) {
        task_queue[i].id = i;
        task_queue[i].duration = rand() % 10 + 1;
    }

    // Signal that there are tasks in the queue
    sem_post(&task_completed);

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy mutex and semaphore
    pthread_mutex_destroy(&mutex);
    sem_destroy(&task_completed);

    return 0;
}