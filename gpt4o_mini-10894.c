//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50

typedef struct {
    char name[TASK_NAME_LENGTH];
    int interval; // Interval in seconds
    int next_run; // Time in seconds when the task should next run
    void (*task_function)(); // Pointer to the task function
} Task;

static Task task_list[MAX_TASKS];
static int task_count = 0;

void schedule_task(char *name, int interval, void (*task_function)()) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LENGTH);
        task_list[task_count].interval = interval;
        task_list[task_count].next_run = time(NULL) + interval; // Schedule next run
        task_list[task_count].task_function = task_function;
        task_count++;
        printf("Task '%s' scheduled with an interval of %d seconds.\n", name, interval);
    } else {
        printf("Error: Max tasks limit reached.\n");
    }
}

void task_manager() {
    while (1) {
        time_t current_time = time(NULL);
        for (int i = 0; i < task_count; i++) {
            if (current_time >= task_list[i].next_run) {
                printf("Executing task: %s\n", task_list[i].name);
                task_list[i].task_function();
                task_list[i].next_run = current_time + task_list[i].interval; // Update next run time
            }
        }
        sleep(1); // Sleep for a second to avoid busy waiting
    }
}

void sample_task_1() {
    printf("Sample Task 1 is running...\n");
}

void sample_task_2() {
    printf("Sample Task 2 is running...\n");
}

void sample_task_3() {
    printf("Sample Task 3 is running...\n");
}

int main() {
    printf("=== Simple C Task Scheduler ===\n");
    
    // Scheduling tasks
    schedule_task("Task 1", 5, sample_task_1);
    schedule_task("Task 2", 10, sample_task_2);
    schedule_task("Task 3", 15, sample_task_3);
    
    // Start the task manager
    task_manager();

    return 0; // Although this line will never be reached, as task_manager runs infinitely
}