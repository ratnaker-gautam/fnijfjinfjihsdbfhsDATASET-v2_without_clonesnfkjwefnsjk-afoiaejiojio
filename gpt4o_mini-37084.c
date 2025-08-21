//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define NUM_TASKS 10

typedef struct {
    int thread_id;
    int *task_queue;
    int *task_completed;
    pthread_mutex_t *mutex;
} thread_data_t;

void *thread_function(void *arg) {
    thread_data_t *data = (thread_data_t *)arg;
    int thread_id = data->thread_id;
    int tasks_processed = 0;

    while (1) {
        pthread_mutex_lock(data->mutex);
        
        // Search for a task to complete
        int task_index = -1;
        for (int i = 0; i < NUM_TASKS; i++) {
            if (data->task_completed[i] == 0) {
                task_index = i;
                data->task_completed[i] = 1; // Mark task as completed
                break;
            }
        }
        pthread_mutex_unlock(data->mutex);
        
        // If no tasks are left, exit the loop
        if (task_index == -1) {
            break;
        }

        // Simulate task processing
        printf("Thread %d is processing task %d\n", thread_id, data->task_queue[task_index]);
        sleep(1); // Simulating time taken to process the task
        tasks_processed++;
    }
    
    printf("Thread %d completed %d tasks\n", thread_id, tasks_processed);
    pthread_exit(NULL);
}

int main() {
    pthread_t threads[NUM_THREADS];
    thread_data_t thread_data[NUM_THREADS];
    int task_queue[NUM_TASKS];       
    int task_completed[NUM_TASKS] = {0}; // 0 means task not completed, 1 means completed
    pthread_mutex_t mutex;

    // Initialize mutex
    pthread_mutex_init(&mutex, NULL);

    // Initialize task queue
    for (int i = 0; i < NUM_TASKS; i++) {
        task_queue[i] = i + 1; // Task values from 1 to NUM_TASKS
    }

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i;
        thread_data[i].task_queue = task_queue;
        thread_data[i].task_completed = task_completed;
        thread_data[i].mutex = &mutex;

        if (pthread_create(&threads[i], NULL, thread_function, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i);
            return 1;
        }
    }

    // Wait for all threads to complete
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Clean up
    pthread_mutex_destroy(&mutex);
    printf("All tasks completed.\n");
    
    return 0;
}