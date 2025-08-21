//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

// Define the number of tasks
#define NUM_TASKS 5
// Define the task function prototype
void *task_func(void *arg);
// Define the task structure
typedef struct task_t {
    pthread_t thread_id;
    int task_num;
    time_t start_time;
    time_t end_time;
} task_t;

// Define the global task array
task_t tasks[NUM_TASKS];

// Define the main function
int main() {
    int i;
    time_t current_time;

    // Initialize the random seed
    srand(time(NULL));

    // Create the tasks
    for (i = 0; i < NUM_TASKS; i++) {
        // Set the task number
        tasks[i].task_num = i + 1;
        // Set the start time to a random time between 0 and 10 seconds
        tasks[i].start_time = rand() % 10;
        // Set the end time to the start time plus a random duration between 1 and 5 seconds
        tasks[i].end_time = tasks[i].start_time + rand() % 5 + 1;
    }

    // Print the task schedule
    printf("Task Schedule:\n");
    printf("Task#\tStart Time\tEnd Time\n");
    for (i = 0; i < NUM_TASKS; i++) {
        printf("%d\t%ld\t%ld\n", tasks[i].task_num, tasks[i].start_time, tasks[i].end_time);
    }

    // Start the tasks
    for (i = 0; i < NUM_TASKS; i++) {
        pthread_create(&tasks[i].thread_id, NULL, task_func, &tasks[i]);
    }

    // Join the tasks
    for (i = 0; i < NUM_TASKS; i++) {
        pthread_join(tasks[i].thread_id, NULL);
    }

    return 0;
}

// Define the task function
void *task_func(void *arg) {
    task_t *task = arg;
    time_t start_time = task->start_time;
    time_t end_time = task->end_time;

    // Wait for the start time
    while (difftime(time(NULL), start_time) > 0) {
        sleep(1);
    }

    // Do the task
    printf("Task#%d started at %ld and ended at %ld\n", task->task_num, time(NULL), end_time);

    // Wait for the end time
    while (difftime(time(NULL), end_time) < 0) {
        sleep(1);
    }

    return NULL;
}