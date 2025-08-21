//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_TASKS 10
#define MAX_PRIORITIES 10

typedef struct task {
    char name[50];
    int priority;
    int duration;
    int start_time;
    int end_time;
} Task;

void add_task(Task *tasks, int num_tasks, char *name, int priority, int duration) {
    for(int i=0;i<num_tasks;i++) {
        if(tasks[i].name[0] == '\0') {
            strcpy(tasks[i].name, name);
            tasks[i].priority = priority;
            tasks[i].duration = duration;
            tasks[i].start_time = 0;
            tasks[i].end_time = 0;
            return;
        }
    }
    printf("Task list is full!\n");
}

void display_tasks(Task *tasks, int num_tasks) {
    for(int i=0;i<num_tasks;i++) {
        if(tasks[i].name[0]!= '\0') {
            printf("%s | Priority: %d | Duration: %d\n", tasks[i].name, tasks[i].priority, tasks[i].duration);
        }
    }
}

void schedule_tasks(Task *tasks, int num_tasks) {
    int current_time = 0;
    int task_index = 0;
    while(current_time < 1000) {
        for(int i=0;i<num_tasks;i++) {
            if(tasks[i].start_time == current_time && tasks[i].name[0]!= '\0') {
                printf("%s is running...\n", tasks[i].name);
                current_time += tasks[i].duration;
                tasks[i].end_time = current_time;
            }
        }
        current_time++;
    }
}

int main() {
    Task tasks[MAX_TASKS];
    int num_tasks = 0;

    add_task(tasks, num_tasks, "Task 1", 5, 100);
    add_task(tasks, num_tasks, "Task 2", 3, 200);
    add_task(tasks, num_tasks, "Task 3", 8, 50);

    display_tasks(tasks, num_tasks);

    schedule_tasks(tasks, num_tasks);

    return 0;
}