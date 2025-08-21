//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <signal.h>
#include <unistd.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_SIZE 50

typedef struct {
    char name[TASK_NAME_SIZE];
    time_t execution_time;
    void (*task_function)(void);
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, int delay_seconds, void (*task_function)(void)) {
    if (task_count >= MAX_TASKS) {
        printf("Task limit reached. Cannot add more tasks.\n");
        return;
    }

    strncpy(task_list[task_count].name, name, TASK_NAME_SIZE - 1);
    task_list[task_count].name[TASK_NAME_SIZE - 1] = '\0';
    task_list[task_count].execution_time = time(NULL) + delay_seconds;
    task_list[task_count].task_function = task_function;
    task_count++;
}

void execute_task(Task *task) {
    printf("Executing task: %s\n", task->name);
    task->task_function();
}

void schedule_tasks() {
    while (1) {
        time_t current_time = time(NULL);
        for (int i = 0; i < task_count; i++) {
            if (task_list[i].execution_time <= current_time) {
                execute_task(&task_list[i]);

                // Remove task by moving others up
                for (int j = i; j < task_count - 1; j++) {
                    task_list[j] = task_list[j + 1];
                }
                task_count--;
                i--; // Adjust index after removal
            }
        }
        sleep(1); // Sleep to reduce CPU usage
    }
}

void sample_task_1() {
    printf("Sample Task 1 is running.\n");
}

void sample_task_2() {
    printf("Sample Task 2 is running.\n");
}

void sample_task_3() {
    printf("Sample Task 3 is running.\n");
}

void signal_handler(int signal) {
    if (signal == SIGINT) {
        printf("\nScheduler is terminating...\n");
        exit(0);
    }
}

int main() {
    signal(SIGINT, signal_handler); // Allow graceful exit on Ctrl+C

    // Add sample tasks with different delays
    add_task("Task 1", 5, sample_task_1);
    add_task("Task 2", 10, sample_task_2);
    add_task("Task 3", 15, sample_task_3);

    printf("Task Scheduler is running...\n");
    schedule_tasks();

    return 0;
}