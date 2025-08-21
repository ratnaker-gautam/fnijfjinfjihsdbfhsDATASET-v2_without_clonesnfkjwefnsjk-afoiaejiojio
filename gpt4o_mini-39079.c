//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int interval; // in seconds
    time_t next_run;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, int interval) {
    if (task_count >= MAX_TASKS) {
        printf("WARNING: Maximum number of tasks reached!\n");
        return;
    }
    strncpy(task_list[task_count].name, name, MAX_NAME_LENGTH);
    task_list[task_count].interval = interval;
    task_list[task_count].next_run = time(NULL) + interval;
    task_count++;
    printf("Task \"%s\" added with an interval of %d seconds.\n", name, interval);
}

void run_tasks() {
    time_t now = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (now >= task_list[i].next_run) {
            printf("!!!!!!! WOW, it's time to run task: %s !!!!!!!\n", task_list[i].name);
            task_list[i].next_run = now + task_list[i].interval;
        }
    }
}

void list_tasks() {
    printf("Currently Scheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf(" - Task: \"%s\", Interval: %d seconds\n", 
            task_list[i].name, task_list[i].interval);
    }
    printf("Total tasks: %d\n", task_count);
}

void signal_handler(int sig) {
    if (sig == SIGINT) {
        printf("Oh No! Interrupt received. Exiting the Task Scheduler...\n");
        exit(0);
    }
}

void setup_signal_handler() {
    struct sigaction sa;
    sa.sa_handler = signal_handler;
    sa.sa_flags = 0; // No flags
    sigemptyset(&sa.sa_mask);
    sigaction(SIGINT, &sa, NULL);
}

int main() {
    setup_signal_handler();

    // Add some initial task examples
    add_task("Check Disk Usage", 10);
    add_task("Backup Database", 30);
    add_task("Send Notification", 5);

    printf("Task Scheduler is running... Press Ctrl+C to exit.\n");

    while (1) {
        run_tasks();
        sleep(1); // Sleep for a short while to prevent busy waiting
    }

    return 0;
}