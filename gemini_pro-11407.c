//GEMINI-pro DATASET v1.0 Category: Threading Library Implementation ; Style: decentralized
#include <stdlib.h>
#include <stdio.h>
#include <pthread.h>
#include <semaphore.h>

// Define a work queue to store tasks that need to be executed by threads.
struct work_queue {
    pthread_mutex_t lock;
    pthread_cond_t cond;
    struct task_node *head;
    struct task_node *tail;
};

// Define a task node to store a task and a pointer to the next task.
struct task_node {
    void *task;
    struct task_node *next;
};

// Initialize a work queue.
void work_queue_init(struct work_queue *queue) {
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->cond, NULL);
    queue->head = NULL;
    queue->tail = NULL;
}

// Enqueue a task into the work queue.
void work_queue_enqueue(struct work_queue *queue, void *task) {
    // Allocate a new task node.
    struct task_node *node = (struct task_node *)malloc(sizeof(struct task_node));
    if (!node) {
        perror("malloc");
        exit(EXIT_FAILURE);
    }

    // Initialize the task node.
    node->task = task;
    node->next = NULL;

    // Acquire the lock.
    pthread_mutex_lock(&queue->lock);

    // Add the task node to the tail of the queue.
    if (queue->tail) {
        queue->tail->next = node;
    } else {
        queue->head = node;
    }
    queue->tail = node;

    // Release the lock.
    pthread_mutex_unlock(&queue->lock);

    // Signal the condition variable to wake up a waiting thread.
    pthread_cond_signal(&queue->cond);
}

// Dequeue a task from the work queue.
void *work_queue_dequeue(struct work_queue *queue) {
    // Acquire the lock.
    pthread_mutex_lock(&queue->lock);

    // Wait for a task to become available.
    while (!queue->head) {
        pthread_cond_wait(&queue->cond, &queue->lock);
    }

    // Remove the task node from the head of the queue.
    struct task_node *node = queue->head;
    queue->head = node->next;
    if (!queue->head) {
        queue->tail = NULL;
    }

    // Release the lock.
    pthread_mutex_unlock(&queue->lock);

    // Return the task.
    return node->task;
}

// Define a thread function to execute tasks from the work queue.
void *thread_function(void *arg) {
    // Get the work queue.
    struct work_queue *queue = (struct work_queue *)arg;

    // Loop until the work queue is empty.
    while (1) {
        // Dequeue a task from the work queue.
        void *task = work_queue_dequeue(queue);

        // Execute the task.
        // ...

        // Free the task.
        free(task);
    }

    return NULL;
}

int main(int argc, char *argv[]) {
    // Create a work queue.
    struct work_queue queue;
    work_queue_init(&queue);

    // Create a thread pool.
    pthread_t threads[4];
    for (int i = 0; i < 4; i++) {
        pthread_create(&threads[i], NULL, thread_function, &queue);
    }

    // Enqueue tasks into the work queue.
    for (int i = 0; i < 1000; i++) {
        work_queue_enqueue(&queue, malloc(1024));
    }

    // Join the threads.
    for (int i = 0; i < 4; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}