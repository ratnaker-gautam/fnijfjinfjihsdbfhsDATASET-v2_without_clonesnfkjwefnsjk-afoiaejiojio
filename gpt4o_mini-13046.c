//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <string.h>

#define MAX_TASKS 10
#define MAX_DESC_LENGTH 100
#define TASK_INTERVAL 2  // interval for task execution in seconds

typedef struct {
    char description[MAX_DESC_LENGTH];
    void (*task_function)(void);
    int interval;
    time_t last_run;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;
pthread_mutex_t task_mutex;

void example_task1(void) {
    printf("Executing Task 1: Printing Hello World!\n");
}

void example_task2(void) {
    printf("Executing Task 2: Current Time: %s", ctime(&(time_t){time(NULL)}));
}

void example_task3(void) {
    printf("Executing Task 3: Keeping track of tasks!\n");
}

void add_task(const char* description, void (*task_function)(void), int interval) {
    if (task_count >= MAX_TASKS) {
        printf("Error: Maximum task limit reached! Cannot add more tasks.\n");
        return;
    }
    
    pthread_mutex_lock(&task_mutex);
    
    strncpy(task_list[task_count].description, description, MAX_DESC_LENGTH);
    task_list[task_count].task_function = task_function;
    task_list[task_count].interval = interval;
    task_list[task_count].last_run = time(NULL);
    task_count++;
    
    pthread_mutex_unlock(&task_mutex);
}

void* scheduler(void* arg) {
    while (1) {
        pthread_mutex_lock(&task_mutex);
        time_t now = time(NULL);
        
        for (int i = 0; i < task_count; i++) {
            if (difftime(now, task_list[i].last_run) >= task_list[i].interval) {
                task_list[i].task_function();
                task_list[i].last_run = now;
            }
        }
        
        pthread_mutex_unlock(&task_mutex);
        sleep(TASK_INTERVAL);
    }
}

int main() {
    pthread_t scheduler_thread;
    pthread_mutex_init(&task_mutex, NULL);

    // Adding example tasks
    add_task("Task 1 - Print Hello World", example_task1, 5);
    add_task("Task 2 - Print current time", example_task2, 10);
    add_task("Task 3 - Print task status", example_task3, 3);

    // Creating the scheduler thread
    if (pthread_create(&scheduler_thread, NULL, scheduler, NULL) != 0) {
        fprintf(stderr, "Failed to create scheduler thread\n");
        return 1;
    }

    // Main thread can perform other tasks or just wait
    pthread_join(scheduler_thread, NULL);

    // Cleanup
    pthread_mutex_destroy(&task_mutex);
    return 0;
}