//Gemma-7B DATASET v1.0 Category: Task Scheduler ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_TASK_NUMBER 10

typedef struct Task {
    char name[20];
    int priority;
    int start_time;
    int end_time;
} Task;

Task tasks[MAX_TASK_NUMBER];

void schedule_task(Task task) {
    for (int i = 0; i < MAX_TASK_NUMBER; i++) {
        if (tasks[i].priority < task.priority) {
            tasks[i] = task;
            break;
        }
    }
}

int main() {
    Task task1 = {"Task 1", 1, 10, 20};
    schedule_task(task1);

    Task task2 = {"Task 2", 2, 15, 25};
    schedule_task(task2);

    Task task3 = {"Task 3", 3, 20, 30};
    schedule_task(task3);

    Task task4 = {"Task 4", 4, 25, 35};
    schedule_task(task4);

    Task task5 = {"Task 5", 5, 30, 40};
    schedule_task(task5);

    printf("Tasks scheduled:\n");
    for (int i = 0; i < MAX_TASK_NUMBER; i++) {
        if (tasks[i].name[0] != '\0') {
            printf("Name: %s, Priority: %d, Start Time: %d, End Time: %d\n", tasks[i].name, tasks[i].priority, tasks[i].start_time, tasks[i].end_time);
        }
    }

    return 0;
}