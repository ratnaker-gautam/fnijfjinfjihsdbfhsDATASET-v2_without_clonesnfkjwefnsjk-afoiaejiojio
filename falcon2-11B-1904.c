//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <semaphore.h>

#define MAX_TASKS 5
#define MAX_TASK_LENGTH 1000

// Task struct
typedef struct {
    int id;
    char task[MAX_TASK_LENGTH];
    int length;
} Task;

// Task Scheduler struct
typedef struct {
    Task tasks[MAX_TASKS];
    int num_tasks;
    pthread_mutex_t mutex;
    pthread_cond_t cond;
    sem_t sem;
} TaskScheduler;

// Task Scheduler function prototypes
void* task_scheduler(void* arg);
void add_task(TaskScheduler* ts, int id, char* task);
void remove_task(TaskScheduler* ts, int id);
void print_tasks(TaskScheduler* ts);

int main() {
    TaskScheduler ts;

    // Initialize task scheduler
    ts.num_tasks = 0;
    pthread_mutex_init(&ts.mutex, NULL);
    pthread_cond_init(&ts.cond, NULL);
    sem_init(&ts.sem, 0, 0);

    // Add tasks
    add_task(&ts, 1, "Task 1");
    add_task(&ts, 2, "Task 2");
    add_task(&ts, 3, "Task 3");
    add_task(&ts, 4, "Task 4");
    add_task(&ts, 5, "Task 5");

    // Start task scheduler thread
    pthread_t ts_thread;
    pthread_create(&ts_thread, NULL, task_scheduler, (void*)&ts);

    // Wait for task scheduler thread to finish
    pthread_join(ts_thread, NULL);

    // Print tasks
    print_tasks(&ts);

    // Exit
    return 0;
}

// Task Scheduler function implementations
void* task_scheduler(void* arg) {
    TaskScheduler* ts = (TaskScheduler*)arg;

    // Main task scheduler loop
    while (1) {
        // Lock mutex
        pthread_mutex_lock(&ts->mutex);

        // Check if there are tasks to process
        if (ts->num_tasks > 0) {
            // Unlock mutex
            pthread_mutex_unlock(&ts->mutex);

            // Process next task
            int id = -1;
            char* task = NULL;

            // Wait for task semaphore
            sem_wait(&ts->sem);

            // Get task info
            id = ts->tasks[0].id;
            task = ts->tasks[0].task;

            // Unlock semaphore
            sem_post(&ts->sem);

            // Print task
            printf("Task %d: %s\n", id, task);

            // Remove task from task list
            remove_task(&ts, id);

            // Process next task
            if (ts->num_tasks > 0) {
                id = -1;
                task = NULL;

                // Wait for task semaphore
                sem_wait(&ts->sem);

                // Get task info
                id = ts->tasks[0].id;
                task = ts->tasks[0].task;

                // Unlock semaphore
                sem_post(&ts->sem);

                // Print task
                printf("Task %d: %s\n", id, task);

                // Remove task from task list
                remove_task(&ts, id);
            }
        }

        // Increment task count
        ts->num_tasks++;

        // Unlock mutex
        pthread_mutex_unlock(&ts->mutex);

        // Sleep for 1 second
        sleep(1);
    }

    // Exit task scheduler thread
    pthread_exit(NULL);
}

void add_task(TaskScheduler* ts, int id, char* task) {
    ts->tasks[ts->num_tasks].id = id;
    strcpy(ts->tasks[ts->num_tasks].task, task);
    ts->tasks[ts->num_tasks].length = strlen(task);
    ts->num_tasks++;
}

void remove_task(TaskScheduler* ts, int id) {
    for (int i = 0; i < ts->num_tasks; i++) {
        if (ts->tasks[i].id == id) {
            for (int j = i; j < ts->num_tasks - 1; j++) {
                ts->tasks[j] = ts->tasks[j + 1];
            }
            ts->num_tasks--;
            break;
        }
    }
}

void print_tasks(TaskScheduler* ts) {
    printf("Task List:\n");
    for (int i = 0; i < ts->num_tasks; i++) {
        printf("Task %d: %s\n", ts->tasks[i].id, ts->tasks[i].task);
    }
}