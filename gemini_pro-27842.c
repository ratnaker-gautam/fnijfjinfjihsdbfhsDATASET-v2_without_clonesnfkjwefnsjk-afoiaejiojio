//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <pthread.h>
#include <unistd.h>

// A task represents a unit of work to be executed by the scheduler.
typedef struct task {
    void (*function)(void*); // The function to be executed.
    void* argument;         // The argument to be passed to the function.
    time_t scheduled_time;  // The time the task is scheduled to run.
} task;

// A task queue is a collection of tasks that are waiting to be executed.
typedef struct task_queue {
    pthread_mutex_t lock;          // A mutex to protect the queue.
    pthread_cond_t cond;           // A condition variable to wait on when the queue is empty.
    task* tasks;                  // An array of tasks.
    int head;                    // The index of the first task in the queue.
    int tail;                    // The index of the last task in the queue.
    int count;                   // The number of tasks in the queue.
} task_queue;

// Initialize a task queue.
void task_queue_init(task_queue* queue) {
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->cond, NULL);
    queue->tasks = malloc(sizeof(task) * 100);
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
}

// Destroy a task queue.
void task_queue_destroy(task_queue* queue) {
    pthread_mutex_destroy(&queue->lock);
    pthread_cond_destroy(&queue->cond);
    free(queue->tasks);
}

// Add a task to the queue.
void task_queue_add(task_queue* queue, task* task) {
    pthread_mutex_lock(&queue->lock);
    queue->tasks[queue->tail] = *task;
    queue->tail = (queue->tail + 1) % 100;
    queue->count++;
    pthread_cond_signal(&queue->cond);
    pthread_mutex_unlock(&queue->lock);
}

// Get the next task from the queue.
task* task_queue_get(task_queue* queue) {
    pthread_mutex_lock(&queue->lock);
    while (queue->count == 0) {
        pthread_cond_wait(&queue->cond, &queue->lock);
    }
    task* task = &queue->tasks[queue->head];
    queue->head = (queue->head + 1) % 100;
    queue->count--;
    pthread_mutex_unlock(&queue->lock);
    return task;
}

// A worker thread waits for tasks to be added to the queue and then executes them.
void* worker_thread(void* arg) {
    task_queue* queue = (task_queue*) arg;
    while (true) {
        task* task = task_queue_get(queue);
        task->function(task->argument);
    }
    return NULL;
}

// The main function creates a task queue and worker threads and then adds tasks to the queue.
int main() {
    task_queue queue;
    task_queue_init(&queue);

    // Create worker threads.
    pthread_t threads[10];
    for (int i = 0; i < 10; i++) {
        pthread_create(&threads[i], NULL, worker_thread, &queue);
    }

    // Add tasks to the queue.
    for (int i = 0; i < 100; i++) {
        task task;
        task.function = printf;
        task.argument = "Hello, world!\n";
        task.scheduled_time = time(NULL) + i;
        task_queue_add(&queue, &task);
    }

    // Join worker threads.
    for (int i = 0; i < 10; i++) {
        pthread_join(threads[i], NULL);
    }

    // Destroy task queue.
    task_queue_destroy(&queue);

    return 0;
}