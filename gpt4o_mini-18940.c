//GPT-4o-mini DATASET v1.0 Category: Threading Library Implementation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_THREADS 5
#define NUM_TASKS 100

typedef struct {
    int thread_id;
    int *task_array;
    int num_tasks;
} ThreadData;

pthread_mutex_t lock;
int task_completed = 0;

void *process_tasks(void *thread_data) {
    ThreadData *data = (ThreadData *)thread_data;
    
    for (int i = 0; i < data->num_tasks; i++) {
        pthread_mutex_lock(&lock);

        int task_id = data->task_array[task_completed];
        printf("Thread %d processing task %d\n", data->thread_id, task_id);
        task_completed++;

        pthread_mutex_unlock(&lock);
        
        // Simulate task processing time
        usleep(rand() % 100000); // Random delay up to 100 ms
    }

    return NULL;
}

int main() {
    srand(time(NULL));

    pthread_t threads[NUM_THREADS];
    ThreadData thread_data[NUM_THREADS];
    int task_array[NUM_TASKS];

    // Initialize task array
    for (int i = 0; i < NUM_TASKS; i++) {
        task_array[i] = i + 1; // Tasks numbered from 1 to 100
    }

    pthread_mutex_init(&lock, NULL);

    // Create threads
    for (int i = 0; i < NUM_THREADS; i++) {
        thread_data[i].thread_id = i + 1;
        thread_data[i].task_array = task_array;
        thread_data[i].num_tasks = NUM_TASKS / NUM_THREADS; // Distributing tasks

        if (pthread_create(&threads[i], NULL, process_tasks, (void *)&thread_data[i]) != 0) {
            fprintf(stderr, "Error creating thread %d\n", i + 1);
            exit(EXIT_FAILURE);
        }
    }

    // Join threads
    for (int i = 0; i < NUM_THREADS; i++) {
        pthread_join(threads[i], NULL);
    }

    printf("All tasks completed.\n");

    pthread_mutex_destroy(&lock);
    return 0;
}