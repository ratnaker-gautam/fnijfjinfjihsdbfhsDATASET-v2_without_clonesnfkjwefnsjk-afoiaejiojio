//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50
#define TASK_INTERVAL 2 // Interval in seconds for the sake of the demo

typedef struct Task {
    char name[TASK_NAME_LEN];
    int interval; // seconds
    time_t last_run;
    void (*execute)(const char*);
} Task;

void task1(const char* task_name) {
    printf("Executing %s at %ld\n", task_name, time(NULL));
}

void task2(const char* task_name) {
    printf("Executing %s at %ld\n", task_name, time(NULL));
}

void task3(const char* task_name) {
    printf("Executing %s at %ld\n", task_name, time(NULL));
}

void init_tasks(Task* tasks) {
    strcpy(tasks[0].name, "Task1");
    tasks[0].interval = TASK_INTERVAL;
    tasks[0].last_run = time(NULL);
    tasks[0].execute = task1;

    strcpy(tasks[1].name, "Task2");
    tasks[1].interval = TASK_INTERVAL;
    tasks[1].last_run = time(NULL);
    tasks[1].execute = task2;

    strcpy(tasks[2].name, "Task3");
    tasks[2].interval = TASK_INTERVAL;
    tasks[2].last_run = time(NULL);
    tasks[2].execute = task3;
}

void run_scheduler(Task* tasks, int num_tasks) {
    while (1) {
        time_t now = time(NULL);
        for (int i = 0; i < num_tasks; i++) {
            if (difftime(now, tasks[i].last_run) >= tasks[i].interval) {
                tasks[i].execute(tasks[i].name);
                tasks[i].last_run = now;
            }
        }
        sleep(1); // sleep for a while before checking the tasks again
    }
}

void signal_handler(int signum) {
    printf("Scheduler terminated via signal %d\n", signum);
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler); // Graceful termination on Ctrl+C
    
    Task tasks[MAX_TASKS];
    init_tasks(tasks);

    printf("Task Scheduler is running...\n");
    run_scheduler(tasks, 3);

    return 0;
}