//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define NUM_THREADS 5
#define NUM_TASKS 20

// Task structure
typedef struct {
    int task_id;
    int data;
} Task;

// Shared resources
Task task_queue[NUM_TASKS];
int task_count = 0; // Number of tasks added
pthread_mutex_t task_mutex;
pthread_cond_t task_cond;

// Task processing function
void *process_task(void *arg) {
    int thread_id = *((int *)arg);
    while (1) {
        Task task;
        
        // Acquire mutex lock for safe access to the task queue
        pthread_mutex_lock(&task_mutex);
        
        // Wait for tasks to be available if the queue is empty
        while (task_count == 0) {
            pthread_cond_wait(&task_cond, &task_mutex);
        }

        // Get the task from the queue
        task = task_queue[--task_count];
        printf("Thread %d processing task %d with data %d\n", thread_id, task.task_id, task.data);
        
        // Simulate task processing time
        sleep(1);
        
        pthread_mutex_unlock(&task_mutex);
    }
    return NULL;
}

// Function to add a task to the queue
void add_task(int task_id, int data) {
    pthread_mutex_lock(&task_mutex);
    
    if (task_count < NUM_TASKS) {
        task_queue[task_count].task_id = task_id;
        task_queue[task_count].data = data;
        task_count++;
        
        // Notify one of the waiting threads
        pthread_cond_signal(&task_cond);
    }
    
    pthread_mutex_unlock(&task_mutex);
}

int main() {
    pthread_t threads[NUM_THREADS];
    int thread_ids[NUM_THREADS];

    // Initialize mutex and condition variable
    pthread_mutex_init(&task_mutex, NULL);
    pthread_cond_init(&task_cond, NULL);

    // Create worker threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_ids[i] = i;
        pthread_create(&threads[i], NULL, process_task, (void *)&thread_ids[i]);
    }

    // Add tasks to the queue
    for (int i = 0; i < NUM_TASKS; i++) {
        add_task(i, i * 10); // Simulating data for each task
        sleep(1); // Simulating time to add the next task
    }

    // Wait for threads to finish (In real scenario, we'd have a way to signal the end of processing)
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_cancel(threads[i]); // We are cancelling threads for simplicity, a better approach would be to signal them to stop gracefully.
    }

    // Clean up resources
    pthread_mutex_destroy(&task_mutex);
    pthread_cond_destroy(&task_cond);

    return 0;
}