//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_PRIORITY 10

typedef struct task {
    char name[30];
    int priority;
    int duration;
    int start_time;
    int end_time;
} Task;

void add_task(Task tasks[], int count, char name[], int priority, int duration) {
    if (count >= MAX_TASKS) {
        printf("Error: Too many tasks.\n");
        return;
    }

    int i;
    for (i = 0; i < count; i++) {
        if (tasks[i].priority == 0) {
            tasks[i].priority = priority;
            strcpy(tasks[i].name, name);
            tasks[i].duration = duration;
            tasks[i].start_time = 0;
            tasks[i].end_time = 0;
            return;
        }
    }

    tasks[count].priority = priority;
    strcpy(tasks[count].name, name);
    tasks[count].duration = duration;
    tasks[count].start_time = 0;
    tasks[count].end_time = 0;
    count++;
}

void schedule_tasks(Task tasks[], int count) {
    int i, j;
    for (i = 0; i < count; i++) {
        if (tasks[i].priority > 0 && tasks[i].start_time == 0) {
            for (j = 0; j < i; j++) {
                if (tasks[j].priority > 0 && tasks[j].end_time > tasks[i].start_time) {
                    tasks[i].start_time = tasks[j].end_time;
                }
            }
            tasks[i].start_time += tasks[i].duration;
            tasks[i].end_time = tasks[i].start_time;
        }
    }
}

void print_tasks(Task tasks[], int count) {
    int i;
    for (i = 0; i < count; i++) {
        if (tasks[i].priority > 0) {
            printf("%s: %d -> %d\n", tasks[i].name, tasks[i].start_time, tasks[i].end_time);
        }
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int count = 0;

    add_task(tasks, count, "Gather Resources", 5, 7200);
    add_task(tasks, count, "Fortify Shelter", 7, 3600);
    add_task(tasks, count, "Hunt for Food", 3, 1800);
    add_task(tasks, count, "Scavenge for Supplies", 4, 2400);
    add_task(tasks, count, "Defend Against Raiders", 10, 0);

    schedule_tasks(tasks, count);
    print_tasks(tasks, count);

    return 0;
}