//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define MAX_TASKS 10

typedef struct {
    int id;
    int priority;
    int period;
    int burst;
    int remaining_burst;
    int last_time;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;

void print_tasks() {
    printf("Task ID\tPriority\tPeriod\tBurst\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("%d\t%d\t%d\t%d\n", tasks[i].id, tasks[i].priority, tasks[i].period, tasks[i].burst);
    }
}

int add_task(int id, int priority, int period, int burst) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Maximum number of tasks reached\n");
        return -1;
    }

    tasks[num_tasks].id = id;
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].period = period;
    tasks[num_tasks].burst = burst;
    tasks[num_tasks].remaining_burst = burst;
    tasks[num_tasks].last_time = 0;

    num_tasks++;

    return 0;
}

void execute_task(int task_id) {
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].id == task_id) {
            tasks[i].remaining_burst--;
            if (tasks[i].remaining_burst == 0) {
                tasks[i].last_time = 0;
            } else {
                tasks[i].last_time += tasks[i].period;
            }
            break;
        }
    }
}

void* task_scheduler(void* arg) {
    while (1) {
        int current_time = time(NULL);

        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].last_time <= current_time && tasks[i].remaining_burst > 0) {
                execute_task(i);
            }
        }

        sleep(1);
    }

    return NULL;
}

int main() {
    add_task(1, 3, 5, 2);
    add_task(2, 2, 3, 1);
    add_task(3, 1, 2, 2);

    print_tasks();

    pthread_t thread_id;
    pthread_create(&thread_id, NULL, task_scheduler, NULL);

    while (1) {
        sleep(1);
    }

    return 0;
}