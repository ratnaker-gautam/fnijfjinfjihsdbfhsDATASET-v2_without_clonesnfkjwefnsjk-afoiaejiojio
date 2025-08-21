//MISTRAL-7B DATASET v1.0 Category: Task Scheduler ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_TASKS 10

typedef struct {
    int pid;
    int priority;
    char name[50];
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

void add_task(int pid, const char *name, int priority) {
    if (num_tasks >= MAX_TASKS) {
        printf("Task queue is full.\n");
        return;
    }

    strcpy(tasks[num_tasks].name, name);
    tasks[num_tasks].pid = pid;
    tasks[num_tasks].priority = priority;
    num_tasks++;
}

void execute_next_task() {
    int i;
    int next_task = -1;

    for (i = 0; i < num_tasks; i++) {
        if (tasks[i].priority > next_task && tasks[i].pid != -1) { // Check if task is ready to execute
            next_task = i;
        }
    }

    if (next_task != -1) {
        printf("Executing task %s (pid: %d) with priority %d\n", tasks[next_task].name, tasks[next_task].pid, tasks[next_task].priority);
        tasks[next_task].pid = -1; // Mark the task as executed
        num_tasks--; // Decrease the number of tasks in the queue
    } else {
        printf("No tasks to execute.\n");
    }
}

int main() {
    pid_t pid;
    int priority;
    char name[50];

    add_task(1, "Task1", 4);
    add_task(2, "Task2", 3);
    add_task(3, "Task3", 1);
    add_task(4, "Task4", 4);
    add_task(5, "Task5", 2);

    for (int i = 0; i < 5; i++) {
        scanf("%s %d", name, &priority);
        pid = fork();

        if (pid == 0) {
            add_task(getpid(), name, priority);
            printf("Child %d executed task %s (pid: %d) with priority %d\n", getpid(), name, getpid(), priority);
            exit(0);
        } else if (pid > 0) {
            execute_next_task();
        } else {
            perror("Fork failed");
            exit(1);
        }
    }

    execute_next_task();

    return 0;
}