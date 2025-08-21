//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <signal.h>
#include <time.h>
#include <string.h>
#include <errno.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 50
#define TASK_INTERVAL 1 // in seconds

typedef struct {
    char name[TASK_NAME_LENGTH];
    time_t next_run;
    void (*task_function)();
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void task_hello() {
    printf("Hello from Task: %s! Current Time: %s", task_list[0].name, ctime(&(time_t){time(NULL)}));
}

void task_time() {
    printf("Current Time Task: %s! Current Time: %s", task_list[1].name, ctime(&(time_t){time(NULL)}));
}

void add_task(const char *name, void (*task_function)()) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LENGTH);
        task_list[task_count].task_function = task_function;
        task_list[task_count].next_run = time(NULL) + TASK_INTERVAL;
        task_count++;
    } else {
        fprintf(stderr, "Failed to add task: Maximum task limit reached.\n");
    }
}

void run_tasks() {
    time_t current_time = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (current_time >= task_list[i].next_run) {
            task_list[i].task_function();
            task_list[i].next_run = current_time + TASK_INTERVAL;
        }
    }
}

void signal_handler(int signum) {
    printf("\nScheduler stopping on signal %d\n", signum);
    exit(0);
}

int main() {
    // Setup signal handler
    signal(SIGINT, signal_handler);

    // Adding tasks
    add_task("Hello Task", task_hello);
    add_task("Time Task", task_time);

    printf("Task Scheduler is starting. Press Ctrl+C to stop.\n");

    while (1) {
        run_tasks();
        sleep(1); // Adjust sleep to not overwhelm the CPU
    }

    return 0;
}