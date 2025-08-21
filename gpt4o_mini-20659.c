//GPT-4o-mini DATASET v1.0 Category: Educational ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_TASKS 5

typedef struct {
    int task_id;
} task_data_t;

void* perform_task(void* arg) {
    task_data_t* data = (task_data_t*)arg;
    int task_id = data->task_id;

    // Simulate different workloads using sleep
    int sleep_time = rand() % 5 + 1; // Sleep for 1 to 5 seconds
    printf("Task %d is starting, will take %d seconds.\n", task_id, sleep_time);
    sleep(sleep_time);
    printf("Task %d is completed.\n", task_id);

    free(data);
    return NULL;
}

int main() {
    srand(time(NULL)); // Seed the random number generator
    pthread_t threads[NUM_TASKS];

    // Create and start the tasks asynchronously
    for (int i = 0; i < NUM_TASKS; i++) {
        task_data_t* data = malloc(sizeof(task_data_t));
        if (data == NULL) {
            fprintf(stderr, "Error allocating memory\n");
            return 1;
        }
        data->task_id = i + 1;

        if (pthread_create(&threads[i], NULL, perform_task, data) != 0) {
            fprintf(stderr, "Error creating thread for task %d\n", i + 1);
            free(data);
            return 1;
        }
    }

    // Wait for all tasks to complete
    for (int i = 0; i < NUM_TASKS; i++) {
        if (pthread_join(threads[i], NULL) != 0) {
            fprintf(stderr, "Error joining thread for task %d\n", i + 1);
        }
    }

    printf("All tasks completed.\n");
    return 0;
}