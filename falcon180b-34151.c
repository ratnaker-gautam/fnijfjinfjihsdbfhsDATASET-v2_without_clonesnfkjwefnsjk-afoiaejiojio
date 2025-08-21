//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: multivariable
#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<time.h>
#include<pthread.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LEN 100
#define MAX_TASK_INTERVAL_SECONDS 1000

typedef struct {
    char name[MAX_TASK_NAME_LEN];
    int interval_seconds;
    time_t last_run_time;
    pthread_t thread_id;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

void *run_task(void *arg) {
    Task *task = arg;
    while(1) {
        time_t current_time = time(NULL);
        if(difftime(current_time, task->last_run_time) >= task->interval_seconds) {
            printf("Running task %s\n", task->name);
            task->last_run_time = current_time;
        }
        sleep(1);
    }
    return NULL;
}

void add_task(char *name, int interval_seconds) {
    if(num_tasks >= MAX_TASKS) {
        printf("Maximum number of tasks reached\n");
        return;
    }
    strcpy(tasks[num_tasks].name, name);
    tasks[num_tasks].interval_seconds = interval_seconds;
    tasks[num_tasks].last_run_time = 0;
    pthread_create(&tasks[num_tasks].thread_id, NULL, run_task, &tasks[num_tasks]);
    num_tasks++;
}

int main() {
    add_task("Task 1", 5);
    add_task("Task 2", 10);
    add_task("Task 3", 15);
    while(1) {
        sleep(1);
    }
    return 0;
}