//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

// Function prototypes
void *task1(void *arg);
void *task2(void *arg);
void *task3(void *arg);

// Array to hold task IDs
pthread_t tasks[3];

// Function to create and start tasks
void create_tasks() {
    int i;

    // Create and start task 1
    pthread_create(&tasks[0], NULL, task1, NULL);

    // Create and start task 2
    pthread_create(&tasks[1], NULL, task2, NULL);

    // Create and start task 3
    pthread_create(&tasks[2], NULL, task3, NULL);
}

// Main function
int main() {
    // Create tasks
    create_tasks();

    // Wait for tasks to finish
    for (int i = 0; i < 3; i++) {
        pthread_join(tasks[i], NULL);
    }

    return 0;
}

// Task 1 function
void *task1(void *arg) {
    // Print task 1 message
    printf("Task 1\n");

    // Sleep for 1 second
    sleep(1);

    return NULL;
}

// Task 2 function
void *task2(void *arg) {
    // Print task 2 message
    printf("Task 2\n");

    // Sleep for 2 seconds
    sleep(2);

    return NULL;
}

// Task 3 function
void *task3(void *arg) {
    // Print task 3 message
    printf("Task 3\n");

    // Sleep for 3 seconds
    sleep(3);

    return NULL;
}