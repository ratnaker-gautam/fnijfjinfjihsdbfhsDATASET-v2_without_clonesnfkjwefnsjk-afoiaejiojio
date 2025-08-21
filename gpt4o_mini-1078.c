//GPT-4o-mini DATASET v1.0 Category: Performance-Critical Component ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_WORKERS 5
#define NUM_TASKS 100

typedef struct {
    int id;
    int task_count;
} WorkerData;

typedef struct {
    int task_id;
    int priority;
} Task;

Task task_queue[NUM_TASKS];
pthread_mutex_t task_mutex = PTHREAD_MUTEX_INITIALIZER;
pthread_cond_t task_cond = PTHREAD_COND_INITIALIZER;
int task_index = 0;

void *worker_function(void *arg) {
    WorkerData *data = (WorkerData *)arg;
    int completed_tasks = 0;

    while (completed_tasks < data->task_count) {
        pthread_mutex_lock(&task_mutex);

        while (task_index == 0) {
            pthread_cond_wait(&task_cond, &task_mutex);
        }

        task_index--;
        Task task = task_queue[task_index];
        printf("Worker %d processing task %d with priority %d\n", data->id, task.task_id, task.priority);

        pthread_mutex_unlock(&task_mutex);
        usleep(100000); // Simulate task processing time
        completed_tasks++;
    }

    printf("Worker %d completed %d tasks.\n", data->id, completed_tasks);
    return NULL;
}

void generate_tasks() {
    for (int i = 0; i < NUM_TASKS; i++) {
        task_queue[i].task_id = i + 1;
        task_queue[i].priority = rand() % 10; // Random priority between 0 and 9
    }
}

void enqueue_tasks() {
    pthread_mutex_lock(&task_mutex);
    for (int i = 0; i < NUM_TASKS; i++) {
        task_queue[i].task_id = i + 1;
        task_queue[i].priority = rand() % 10; // Random priority between 0 and 9
        task_index++;
        pthread_cond_signal(&task_cond);
    }
    pthread_mutex_unlock(&task_mutex);
}

int main() {
    srand(time(0));
    pthread_t workers[NUM_WORKERS];
    WorkerData worker_data[NUM_WORKERS];

    // Generate initial tasks
    generate_tasks();
    
    // Initialize worker data and create threads
    for (int i = 0; i < NUM_WORKERS; i++) {
        worker_data[i].id = i + 1;
        worker_data[i].task_count = (NUM_TASKS / NUM_WORKERS) + (i < NUM_TASKS % NUM_WORKERS);
        pthread_create(&workers[i], NULL, worker_function, &worker_data[i]);
    }

    // Enqueue tasks
    enqueue_tasks();

    // Wait for all worker threads to finish
    for (int i = 0; i < NUM_WORKERS; i++) {
        pthread_join(workers[i], NULL);
    }

    printf("All tasks completed successfully.\n");
    pthread_mutex_destroy(&task_mutex);
    pthread_cond_destroy(&task_cond);
    
    return 0;
}