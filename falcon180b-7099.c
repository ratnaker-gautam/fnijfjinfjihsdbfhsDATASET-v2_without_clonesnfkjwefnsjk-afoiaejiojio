//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 10

// Task structure
typedef struct {
    int id;
    void (*function)(void *);
    void *param;
} Task;

// Task queue
Task tasks[MAX_TASKS];
int front = -1, rear = -1;

// Mutex for task queue
pthread_mutex_t mutex = PTHREAD_MUTEX_INITIALIZER;

// Function to add a task to the queue
void add_task(int id, void (*function)(void *), void *param) {
    pthread_mutex_lock(&mutex);

    if (rear == MAX_TASKS - 1) {
        printf("Task queue is full\n");
        pthread_mutex_unlock(&mutex);
        return;
    }

    if (front == -1) {
        front = 0;
    }

    tasks[++rear].id = id;
    tasks[rear].function = function;
    tasks[rear].param = param;

    printf("Task %d added to the queue\n", id);

    pthread_mutex_unlock(&mutex);
}

// Function to remove a task from the queue
void remove_task() {
    pthread_mutex_lock(&mutex);

    if (front == -1 || front > rear) {
        printf("Task queue is empty\n");
        pthread_mutex_unlock(&mutex);
        return;
    }

    printf("Task %d removed from the queue\n", tasks[front].id);

    front++;

    if (front > rear) {
        front = rear = -1;
    }

    pthread_mutex_unlock(&mutex);
}

// Function to execute a task
void execute_task(void *param) {
    Task task = tasks[front];
    task.function(task.param);
    remove_task();
}

// Main function
int main() {
    pthread_t threads[MAX_TASKS];

    // Add tasks to the queue
    add_task(1, &execute_task, NULL);
    add_task(2, &execute_task, NULL);
    add_task(3, &execute_task, NULL);

    // Create threads for each task
    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_create(&threads[i], NULL, (void *)execute_task, NULL);
    }

    // Join threads
    for (int i = 0; i < MAX_TASKS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}