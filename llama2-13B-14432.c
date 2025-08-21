//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_THREADS 4
#define MAX_NUMBER 100

// Structure to store the factorial calculation tasks
typedef struct {
    int number;  // The number for which to calculate the factorial
    int result; // The result of the factorial calculation
} factorial_task_t;

// Function to create a new factorial calculation task
void* create_task(void* arg) {
    factorial_task_t* task = arg;
    int number = task->number;
    int result = 1;

    // Calculate the factorial
    for (int i = 1; i <= number; i++) {
        result *= i;
    }

    // Print the result
    printf("Thread %d: %d!\n", task->number, result);

    return NULL;
}

// Function to execute the factorial calculation tasks
void execute_tasks(factorial_task_t* tasks, int num_tasks) {
    pthread_t threads[MAX_THREADS];
    pthread_attr_t attr;

    // Create the threads
    for (int i = 0; i < num_tasks; i++) {
        pthread_create(&threads[i], &attr, create_task, &tasks[i]);
    }

    // Wait for the threads to finish
    for (int i = 0; i < num_tasks; i++) {
        pthread_join(threads[i], NULL);
    }
}

int main() {
    // Create the factorial calculation tasks
    factorial_task_t tasks[MAX_NUMBER];
    for (int i = 0; i < MAX_NUMBER; i++) {
        tasks[i].number = i;
        tasks[i].result = 1;
    }

    // Execute the tasks
    execute_tasks(tasks, MAX_NUMBER);

    return 0;
}