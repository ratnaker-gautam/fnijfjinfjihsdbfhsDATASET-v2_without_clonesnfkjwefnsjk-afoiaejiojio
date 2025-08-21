//Falcon-180B DATASET v1.0 Category: Task Scheduler ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <time.h>

#define MAX_TASKS 10
#define MAX_TASK_NAME_LEN 100

typedef struct {
    char name[MAX_TASK_NAME_LEN];
    int interval;
    int next_run_time;
    int priority;
} Task;

Task tasks[MAX_TASKS];
int num_tasks = 0;

void add_task(char* name, int interval, int priority) {
    if (num_tasks >= MAX_TASKS) {
        printf("Maximum number of tasks reached.\n");
        return;
    }

    strncpy(tasks[num_tasks].name, name, MAX_TASK_NAME_LEN);
    tasks[num_tasks].interval = interval;
    tasks[num_tasks].priority = priority;
    tasks[num_tasks].next_run_time = time(NULL) + interval;
    num_tasks++;
}

void run_tasks() {
    while (1) {
        time_t current_time = time(NULL);
        int task_index = -1;
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].next_run_time <= current_time) {
                task_index = i;
                break;
            }
        }

        if (task_index!= -1) {
            printf("Running task %s...\n", tasks[task_index].name);
            pid_t pid = fork();

            if (pid == -1) {
                printf("Failed to fork.\n");
            } else if (pid == 0) {
                execlp(tasks[task_index].name, tasks[task_index].name, NULL);
            } else {
                waitpid(pid, NULL, 0);
            }

            tasks[task_index].next_run_time = current_time + tasks[task_index].interval;
        }

        sleep(1);
    }
}

void signal_handler(int signal) {
    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].next_run_time <= time(NULL)) {
            printf("Running task %s...\n", tasks[i].name);
            pid_t pid = fork();

            if (pid == -1) {
                printf("Failed to fork.\n");
            } else if (pid == 0) {
                execlp(tasks[i].name, tasks[i].name, NULL);
            } else {
                waitpid(pid, NULL, 0);
            }

            tasks[i].next_run_time = time(NULL) + tasks[i].interval;
        }
    }
}

int main() {
    signal(SIGALRM, signal_handler);

    add_task("task1.sh", 5, 1);
    add_task("task2.sh", 10, 2);
    add_task("task3.sh", 15, 3);

    run_tasks();

    return 0;
}