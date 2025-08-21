//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <semaphore.h>
#include <unistd.h>

#define NUM_WORKERS 4
#define TASK_QUEUE_SIZE 10

typedef struct {
    int task_id;
    int value1, value2;
} Task;

typedef struct {
    Task tasks[TASK_QUEUE_SIZE];
    int front;
    int rear;
    sem_t empty;
    sem_t full;
    pthread_mutex_t lock;
} TaskQueue;

TaskQueue task_queue;

void init_task_queue() {
    task_queue.front = 0;
    task_queue.rear = 0;
    sem_init(&task_queue.empty, 0, TASK_QUEUE_SIZE);
    sem_init(&task_queue.full, 0, 0);
    pthread_mutex_init(&task_queue.lock, NULL);
}

void enqueue(Task task) {
    sem_wait(&task_queue.empty);
    pthread_mutex_lock(&task_queue.lock);
    
    task_queue.tasks[task_queue.rear] = task;
    task_queue.rear = (task_queue.rear + 1) % TASK_QUEUE_SIZE;

    pthread_mutex_unlock(&task_queue.lock);
    sem_post(&task_queue.full);
}

Task dequeue() {
    sem_wait(&task_queue.full);
    pthread_mutex_lock(&task_queue.lock);
    
    Task task = task_queue.tasks[task_queue.front];
    task_queue.front = (task_queue.front + 1) % TASK_QUEUE_SIZE;

    pthread_mutex_unlock(&task_queue.lock);
    sem_post(&task_queue.empty);
    
    return task;
}

void* worker_thread(void* arg) {
    while (1) {
        Task task = dequeue();
        printf("Worker Thread %lu processing Task ID %d: %d + %d\n", 
            pthread_self(), task.task_id, task.value1, task.value2);
        int result = task.value1 + task.value2; // Simulate a computation
        printf("Worker Thread %lu finished Task ID %d: Result = %d\n", 
            pthread_self(), task.task_id, result);
        sleep(1); // Simulate time taken to process a task
    }
    return NULL;
}

int main() {
    pthread_t workers[NUM_WORKERS];
    init_task_queue();

    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_create(&workers[i], NULL, worker_thread, NULL);
    }

    for (int i = 0; i < 20; i++) {
        Task task;
        task.task_id = i;
        task.value1 = rand() % 100;
        task.value2 = rand() % 100;
        enqueue(task);
        printf("Main thread enqueued Task ID %d: %d + %d\n", 
            task.task_id, task.value1, task.value2);
        sleep(2); // Simulate time taken to create a new task
    }

    // Give the workers some time to finish processing tasks
    sleep(10);

    // Cleanup
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_cancel(workers[i]);
    }

    sem_destroy(&task_queue.empty);
    sem_destroy(&task_queue.full);
    pthread_mutex_destroy(&task_queue.lock);

    return 0;
}