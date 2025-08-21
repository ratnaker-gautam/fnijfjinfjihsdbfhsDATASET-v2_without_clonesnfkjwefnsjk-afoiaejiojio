//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define TASK_NAME_LEN 50

typedef void (*taskFunction)(void);

typedef struct Task {
    char name[TASK_NAME_LEN]; 
    taskFunction func; 
    int interval;  
    time_t next_run;  
} Task;

Task task_list[MAX_TASKS];
int task_count = 0;

void example_task_1() {
    printf("Task 1 is running at %ld\n", time(NULL));
}

void example_task_2() {
    printf("Task 2 is running at %ld\n", time(NULL));
}

void add_task(const char *name, taskFunction func, int interval) {
    if (task_count < MAX_TASKS) {
        strncpy(task_list[task_count].name, name, TASK_NAME_LEN - 1);
        task_list[task_count].func = func;
        task_list[task_count].interval = interval;
        task_list[task_count].next_run = time(NULL) + interval;
        task_count++;
    } else {
        printf("Cannot add more tasks. Limit reached.\n");
    }
}

void run_task(Task *task) {
    if (task->func != NULL) {
        task->func();
        task->next_run = time(NULL) + task->interval; 
    }
}

void scheduler_run() {
    while (1) {
        for (int i = 0; i < task_count; i++) {
            if (time(NULL) >= task_list[i].next_run) {
                run_task(&task_list[i]);
            }
        }
        sleep(1); 
    }
}

void sigint_handler(int sig) {
    printf("Scheduler shutting down...\n");
    exit(0);
}

int main() {
    signal(SIGINT, sigint_handler);
    
    add_task("ExampleTask1", example_task_1, 2); 
    add_task("ExampleTask2", example_task_2, 3); 

    printf("Task Scheduler initialized with %d tasks.\n", task_count);
    printf("Press Ctrl+C to shutdown.\n");

    scheduler_run(); 

    return 0; 
}