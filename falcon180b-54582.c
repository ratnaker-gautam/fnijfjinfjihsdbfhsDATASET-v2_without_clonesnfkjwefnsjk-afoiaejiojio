//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <time.h>

#define MAX_TASKS 10

typedef struct {
    int id;
    char *name;
    int duration;
    int start_time;
    int end_time;
    int status;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;
int current_time = 0;

void add_task(int id, char *name, int duration) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Maximum number of tasks reached.\n");
        return;
    }

    tasks[num_tasks].id = id;
    tasks[num_tasks].name = name;
    tasks[num_tasks].duration = duration;
    tasks[num_tasks].start_time = current_time;
    tasks[num_tasks].end_time = current_time + duration;
    tasks[num_tasks].status = 0;

    num_tasks++;
}

void display_tasks() {
    printf("ID\tName\tDuration\tStart Time\tEnd Time\tStatus\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%d\t%s\t%d\t%d\t%d\t%d\n", tasks[i].id, tasks[i].name, tasks[i].duration, tasks[i].start_time, tasks[i].end_time, tasks[i].status);
    }
}

void run_tasks() {
    while (num_tasks > 0) {
        current_time++;

        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].start_time == current_time && tasks[i].status == 0) {
                tasks[i].status = 1;
            } else if (tasks[i].end_time == current_time && tasks[i].status == 1) {
                tasks[i].status = 2;
            }
        }

        display_tasks();

        sleep(1);
    }
}

int main() {
    add_task(1, "Task 1", 10);
    add_task(2, "Task 2", 20);
    add_task(3, "Task 3", 30);

    run_tasks();

    return 0;
}