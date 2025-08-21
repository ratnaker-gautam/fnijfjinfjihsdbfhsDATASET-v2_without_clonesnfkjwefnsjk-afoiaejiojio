//GPT-4o-mini DATASET v1.0 Category: Task Scheduler ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <time.h>

#define MAX_TASKS 10
#define NAME_LEN 50

typedef struct {
    char name[NAME_LEN];
    int interval;   // in seconds
    int repeat;     // how many times to repeat
    int count;      // current count of executions
    time_t last_run;
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void execute_task(Task *task) {
    printf("Executing Task: %s\n", task->name);
    // Simulating task execution with sleep
    sleep(1);  
    task->last_run = time(NULL);
    task->count++;
}

void add_task(const char *name, int interval, int repeat) {
    if (task_count >= MAX_TASKS) {
        printf("Max task limit reached!\n");
        return;
    }
    
    strncpy(tasks[task_count].name, name, NAME_LEN);
    tasks[task_count].interval = interval;
    tasks[task_count].repeat = repeat;
    tasks[task_count].count = 0;
    tasks[task_count].last_run = 0; // Initialize last_run time
    task_count++;
    printf("Added Task: %s, Interval: %d, Repeat: %d\n",
           name, interval, repeat);
}

void alarm_handler(int signum) {
    time_t current_time = time(NULL);
    
    for (int i = 0; i < task_count; i++) {
        Task *task = &tasks[i];
        
        if (task->count < task->repeat &&
            difftime(current_time, task->last_run) >= task->interval) {
            execute_task(task);
        }
    }
}

int main() {
    signal(SIGALRM, alarm_handler);
    
    add_task("Task 1", 2, 5);
    add_task("Task 2", 3, 3);
    add_task("Task 3", 5, 2);
    
    while (1) {
        alarm(1);  // Set an alarm to trigger every second
        pause();    // Wait for the alarm signal
    }
    
    return 0;  // This line is never reached
}