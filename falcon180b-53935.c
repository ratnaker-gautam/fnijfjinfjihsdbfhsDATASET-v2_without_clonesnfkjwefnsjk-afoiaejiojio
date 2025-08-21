//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10

struct task {
    int id;
    int priority;
    int period;
    int deadline;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int start_time;
    int end_time;
    int status;
};

void *task_scheduler(void *arg) {
    struct task *tasks = (struct task *) arg;
    int i, j;
    int current_time = 0;
    int completed_tasks = 0;
    int context_switches = 0;

    for (i = 0; i < MAX_TASKS; i++) {
        tasks[i].status = 0;
    }

    while (completed_tasks < MAX_TASKS) {
        for (i = 0; i < MAX_TASKS; i++) {
            if (tasks[i].status == 0 && tasks[i].start_time <= current_time) {
                tasks[i].status = 1;
                current_time += tasks[i].burst_time;
                tasks[i].end_time = current_time;
                completed_tasks++;
                context_switches++;
            }
        }
        current_time++;
    }

    printf("Total context switches: %d\n", context_switches);

    for (i = 0; i < MAX_TASKS; i++) {
        printf("Task %d completed at time %d\n", i, tasks[i].end_time);
    }

    return NULL;
}

int main() {
    int i;
    struct task tasks[MAX_TASKS];

    for (i = 0; i < MAX_TASKS; i++) {
        tasks[i].id = i;
        tasks[i].status = 0;
    }

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, task_scheduler, (void *) tasks);

    pthread_join(thread_id, NULL);

    return 0;
}