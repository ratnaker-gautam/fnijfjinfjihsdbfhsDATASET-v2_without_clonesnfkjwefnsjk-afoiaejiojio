//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/time.h>
#include <time.h>

#define MAX_TASKS 100
#define MAX_TASK_NAME_LEN 20

typedef struct task {
    char name[MAX_TASK_NAME_LEN];
    time_t start_time;
    time_t end_time;
    int pid;
} task_t;

task_t tasks[MAX_TASKS];
int num_tasks = 0;

void add_task(char *name, time_t start_time, time_t end_time) {
    if (num_tasks >= MAX_TASKS) {
        fprintf(stderr, "Error: Maximum number of tasks reached (%d).\n", MAX_TASKS);
        return;
    }

    strcpy(tasks[num_tasks].name, name);
    tasks[num_tasks].start_time = start_time;
    tasks[num_tasks].end_time = end_time;
    tasks[num_tasks].pid = -1;
    num_tasks++;
}

void print_tasks() {
    printf("Tasks:\n");
    for (int i = 0; i < num_tasks; i++) {
        printf("  %s: %s - %s (PID: %d)\n", tasks[i].name, ctime(&tasks[i].start_time), ctime(&tasks[i].end_time), tasks[i].pid);
    }
}

void run_tasks() {
    time_t now = time(NULL);

    for (int i = 0; i < num_tasks; i++) {
        if (tasks[i].start_time <= now && tasks[i].end_time >= now) {
            if (tasks[i].pid == -1) {
                tasks[i].pid = fork();

                if (tasks[i].pid == 0) {
                    // Child process
                    execlp(tasks[i].name, tasks[i].name, NULL);
                    perror("Error executing task");
                    exit(1);
                }
            }
        }
    }
}

void reap_tasks() {
    int status;
    pid_t pid;

    while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
        for (int i = 0; i < num_tasks; i++) {
            if (tasks[i].pid == pid) {
                tasks[i].pid = -1;
                break;
            }
        }
    }
}

int main(int argc, char **argv) {
    add_task("task1", time(NULL) + 10, time(NULL) + 30);
    add_task("task2", time(NULL) + 15, time(NULL) + 35);
    add_task("task3", time(NULL) + 20, time(NULL) + 40);

    while (1) {
        run_tasks();
        reap_tasks();
        sleep(1);
    }

    return 0;
}