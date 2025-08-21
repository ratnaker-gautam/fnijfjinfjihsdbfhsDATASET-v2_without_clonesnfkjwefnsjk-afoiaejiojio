//Falcon2-11B DATASET v1.0 Category: Task Scheduler ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

#define MAX_TASKS 10
#define MAX_NAME_LENGTH 20

typedef struct task {
    char name[MAX_NAME_LENGTH];
    int id;
    struct timeval deadline;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

void schedule_task(Task *task) {
    // Check if the task is already scheduled
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].id == task->id) {
            printf("Task '%s' is already scheduled.\n", task->name);
            return;
        }
    }

    // Check if there are no more tasks
    if (num_tasks == MAX_TASKS) {
        printf("Task queue is full.\n");
        return;
    }

    // Add the task to the queue
    tasks[num_tasks].id = task->id;
    strcpy(tasks[num_tasks].name, task->name);
    tasks[num_tasks].deadline = task->deadline;
    num_tasks++;
}

void unschedule_task(int id) {
    // Check if the task is scheduled
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].id == id) {
            // Remove the task from the queue
            for (int j = i; j < num_tasks - 1; j++) {
                tasks[j] = tasks[j + 1];
            }
            num_tasks--;
            break;
        }
    }
}

void print_tasks() {
    for (int i = 0; i < num_tasks; i++) {
        printf("Task %d: %s\n", tasks[i].id, tasks[i].name);
    }
}

void schedule_task_at(int id, struct timeval deadline) {
    // Check if the task is already scheduled
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].id == id) {
            printf("Task '%s' is already scheduled.\n", tasks[i].name);
            return;
        }
    }

    // Check if there are no more tasks
    if (num_tasks == MAX_TASKS) {
        printf("Task queue is full.\n");
        return;
    }

    // Add the task to the queue
    tasks[num_tasks].id = id;
    strcpy(tasks[num_tasks].name, "Task ");
    strcat(tasks[num_tasks].name, tasks[id].name);
    tasks[num_tasks].deadline = deadline;
    num_tasks++;
}

int main() {
    Task task1;
    Task task2;

    memset(&task1, 0, sizeof(task1));
    strcpy(task1.name, "Task 1");
    task1.deadline.tv_sec = 10;
    schedule_task(&task1);

    memset(&task2, 0, sizeof(task2));
    strcpy(task2.name, "Task 2");
    task2.deadline.tv_sec = 5;
    schedule_task(&task2);

    print_tasks();

    // Unschedule task 1
    unschedule_task(1);

    print_tasks();

    // Schedule task 2 at a specific time
    struct timeval deadline2;
    memset(&deadline2, 0, sizeof(deadline2));
    deadline2.tv_sec = 7;
    schedule_task_at(2, deadline2);

    print_tasks();

    return 0;
}