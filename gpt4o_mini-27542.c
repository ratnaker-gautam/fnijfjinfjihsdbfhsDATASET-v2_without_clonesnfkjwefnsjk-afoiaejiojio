//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct Task {
    char name[50];
    int period; // period in seconds
    time_t last_run;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, int period) {
    if (task_count < MAX_TASKS) {
        snprintf(tasks[task_count].name, sizeof(tasks[task_count].name), "%s", name);
        tasks[task_count].period = period;
        tasks[task_count].last_run = time(NULL);
        task_count++;
        printf("Task '%s' added with a period of %d seconds.\n", name, period);
    } else {
        printf("Task limit reached! Cannot add more tasks.\n");
    }
}

void execute_tasks() {
    time_t current_time = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (difftime(current_time, tasks[i].last_run) >= tasks[i].period) {
            printf("Executing task: %s\n", tasks[i].name);
            tasks[i].last_run = current_time; // update last run time
        }
    }
}

void signal_handler(int signum) {
    printf("\nTerminating scheduler, goodbye!\n");
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler); // Capture Ctrl+C signal

    add_task("Task 1: Water plants", 5);
    add_task("Task 2: Feed the cat", 10);
    add_task("Task 3: Check the mail", 15);
    add_task("Task 4: Write in journal", 20);

    printf("Task Scheduler is running...\n");
    printf("Press Ctrl+C to stop.\n");

    while (1) {
        execute_tasks();
        sleep(1); // Sleep for a short duration to prevent busy wait
    }

    return 0;
}