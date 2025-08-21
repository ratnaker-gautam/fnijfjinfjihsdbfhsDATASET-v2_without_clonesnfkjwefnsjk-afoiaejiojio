//Falcon-180B DATASET v1.0 Category: Threading Library Implementation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Define the maximum number of threads
#define MAX_THREADS 10

// Define the number of tasks to be performed
#define NUM_TASKS 100

// Define the structure for the task
typedef struct {
    int task_id;
    int result;
} Task;

// Define the structure for the thread
typedef struct {
    int thread_id;
    pthread_t thread;
    Task task;
} Thread;

// Define the function to be executed by each thread
void *run_thread(void *data) {
    Thread *thread = (Thread *) data;
    int thread_id = thread->thread_id;
    int task_id = thread->task.task_id;
    int result = 0;

    // Perform the task
    result = task_id * 2;

    // Store the result in the task structure
    thread->task.result = result;

    return NULL;
}

// Define the main function
int main() {
    pthread_t threads[MAX_THREADS];
    Thread threads_data[MAX_THREADS];
    int i, j;

    // Initialize the random seed
    srand(time(NULL));

    // Create the tasks
    Task tasks[NUM_TASKS];
    for (i = 0; i < NUM_TASKS; i++) {
        tasks[i].task_id = i + 1;
    }

    // Shuffle the tasks
    for (i = 0; i < NUM_TASKS; i++) {
        int rand_index = rand() % NUM_TASKS;
        Task temp = tasks[i];
        tasks[i] = tasks[rand_index];
        tasks[rand_index] = temp;
    }

    // Create the threads
    for (i = 0; i < MAX_THREADS; i++) {
        threads_data[i].thread_id = i + 1;
        threads_data[i].thread = NULL;
    }

    for (i = 0; i < NUM_TASKS; i++) {
        for (j = 0; j < MAX_THREADS; j++) {
            if (threads_data[j].thread == NULL) {
                threads_data[j].task = tasks[i];
                pthread_create(&threads[j], NULL, run_thread, &threads_data[j]);
                break;
            }
        }
    }

    // Join the threads
    for (i = 0; i < MAX_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    // Print the results
    for (i = 0; i < NUM_TASKS; i++) {
        printf("Task %d result: %d\n", i + 1, tasks[i].result);
    }

    return 0;
}