//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef struct {
    char name[TASK_NAME_LEN];
    int interval;  // in seconds
    int times_to_run;
    int run_count;
    time_t next_run;
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void add_task(const char *name, int interval, int times_to_run) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LEN);
        task_list[task_count].interval = interval;
        task_list[task_count].times_to_run = times_to_run;
        task_list[task_count].run_count = 0;
        task_list[task_count].next_run = time(NULL) + interval;
        task_count++;
    } else {
        printf("Maximum tasks limit reached.\n");
    }
}

void execute_task(Task *task) {
    printf("Executing Task: %s\n", task->name);
    task->run_count++;
    task->next_run = time(NULL) + task->interval;
}

void display_tasks() {
    printf("\nScheduled Tasks:\n");
    for (int i = 0; i < task_count; i++) {
        printf("Task Name: %s, Interval: %d sec, Scheduled Runs: %d, Executed: %d\n",
               task_list[i].name,
               task_list[i].interval,
               task_list[i].times_to_run,
               task_list[i].run_count);
    }
    printf("\n");
}

void signal_handler(int signum) {
    if(signum == SIGINT) {
        printf("\nScheduler shutting down...\n");
        exit(0);
    }
}

void check_and_run_tasks() {
    time_t now = time(NULL);
    for (int i = 0; i < task_count; i++) {
        if (task_list[i].run_count < task_list[i].times_to_run &&
            now >= task_list[i].next_run) {
            execute_task(&task_list[i]);
        }
    }
}

int main() {
    signal(SIGINT, signal_handler); // handle Ctrl+C for graceful shutdown

    add_task("Task_A", 2, 5);
    add_task("Task_B", 3, 3);
    add_task("Task_C", 1, 10);
    
    display_tasks();

    while (1) {
        check_and_run_tasks();
        sleep(1); // sleep for a second to prevent busy waiting
    }

    return 0;
}