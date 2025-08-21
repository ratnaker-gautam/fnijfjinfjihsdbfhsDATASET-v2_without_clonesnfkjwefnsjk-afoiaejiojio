//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define MAX_TASKS 100

typedef struct task {
    int id;
    int priority;
    int duration;
    int start_time;
    int end_time;
    int status;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;
int curr_task = 0;
int curr_time = 0;

void add_task(int id, int priority, int duration) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Maximum number of tasks reached.\n");
        return;
    }

    tasks[num_tasks].id = id;
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].duration = duration;
    tasks[num_tasks].start_time = curr_time + (priority * 10);
    tasks[num_tasks].end_time = tasks[num_tasks].start_time + duration;
    tasks[num_tasks].status = 0;

    num_tasks++;
}

void run_scheduler() {
    while (1) {
        curr_time += 10;

        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].status == 0 && curr_time >= tasks[i].start_time) {
                curr_task = i;
                tasks[curr_task].status = 1;
                break;
            }
        }

        if (curr_task!= -1) {
            printf("Running task %d...\n", tasks[curr_task].id);
        } else {
            printf("No tasks running.\n");
        }

        sleep(1);
    }
}

int main() {
    add_task(1, 1, 50);
    add_task(2, 2, 100);
    add_task(3, 3, 25);

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, run_scheduler, NULL);

    while (1) {
        printf("Current time: %d\n", curr_time);
        for (int i = 0; i < num_tasks; i++) {
            printf("Task %d: ", tasks[i].id);
            if (tasks[i].status == 0) {
                printf("Not started yet.\n");
            } else if (tasks[i].status == 1) {
                printf("Running...\n");
            } else {
                printf("Finished.\n");
            }
        }
        sleep(1);
    }

    return 0;
}