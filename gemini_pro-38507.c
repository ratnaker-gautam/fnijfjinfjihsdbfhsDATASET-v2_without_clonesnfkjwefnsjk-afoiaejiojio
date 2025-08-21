//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/time.h>
#include <time.h>
#include <signal.h>

#define MAX_TASKS 10

typedef struct task {
    char *name;
    char *command;
    int interval;
    int status;
    time_t next_run;
} task;

task tasks[MAX_TASKS];
int num_tasks = 0;

void add_task(char *name, char *command, int interval) {
    if (num_tasks >= MAX_TASKS) {
        printf("Error: Too many tasks\n");
        return;
    }

    tasks[num_tasks].name = strdup(name);
    tasks[num_tasks].command = strdup(command);
    tasks[num_tasks].interval = interval;
    tasks[num_tasks].status = 0;
    tasks[num_tasks].next_run = time(NULL) + interval;
    num_tasks++;
}

void remove_task(char *name) {
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (strcmp(tasks[i].name, name) == 0) {
            free(tasks[i].name);
            free(tasks[i].command);
            memmove(&tasks[i], &tasks[i + 1], (num_tasks - i - 1) * sizeof(task));
            num_tasks--;
            return;
        }
    }

    printf("Error: Task not found\n");
}

void list_tasks() {
    int i;
    for (i = 0; i < num_tasks; i++) {
        printf("%s: %s (%d seconds)\n", tasks[i].name, tasks[i].command, tasks[i].interval);
    }
}

void run_tasks() {
    time_t now = time(NULL);
    int i;
    for (i = 0; i < num_tasks; i++) {
        if (tasks[i].next_run <= now) {
            pid_t pid = fork();
            if (pid == 0) {
                execlp(tasks[i].command, tasks[i].command, NULL);
                exit(0);
            } else if (pid > 0) {
                tasks[i].status = 1;
                tasks[i].next_run = now + tasks[i].interval;
            } else {
                printf("Error: Failed to fork\n");
            }
        }
    }
}

void handle_signal(int signum) {
    switch (signum) {
        case SIGINT:
            printf("Exiting\n");
            exit(0);
            break;
        case SIGCHLD:
            while (waitpid(-1, NULL, WNOHANG) > 0);
            break;
    }
}

int main() {
    signal(SIGINT, handle_signal);
    signal(SIGCHLD, handle_signal);

    add_task("task1", "/bin/echo Hello world", 5);
    add_task("task2", "/bin/ls -l", 10);
    add_task("task3", "/bin/sleep 10", 15);

    while (1) {
        run_tasks();
        sleep(1);
    }

    return 0;
}