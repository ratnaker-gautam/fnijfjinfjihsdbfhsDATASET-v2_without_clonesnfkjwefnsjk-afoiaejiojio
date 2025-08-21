//MISTRAL-7B DATASET v1.0 Category: Task Scheduler ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>

#define MAX_TASKS 10
#define TASK_NAME_LENGTH 32

typedef struct {
    pid_t pid;
    char name[TASK_NAME_LENGTH];
} Task;

Task tasks[MAX_TASKS];
int task_count = 0;

void exec_task(char *name) {
    pid_t pid = fork();

    if (pid == 0) { // Child process
        char *args[] = {"/bin/echo", name, NULL};
        execvp(args[0], args);
        perror("execvp failed");
        exit(EXIT_FAILURE);
    } else if (pid > 0) { // Parent process
        tasks[task_count].pid = pid;
        strcpy(tasks[task_count].name, name);
        task_count++;
        printf("Task %s started with PID %d\n", name, pid);
    } else { // Fork failed
        perror("fork failed");
        exit(EXIT_FAILURE);
    }
}

void wait_for_tasks() {
    for (int i = 0; i < task_count; i++) {
        waitpid(tasks[i].pid, NULL, 0);
        printf("Task %s completed\n", tasks[i].name);
    }
}

int main() {
    char *tasks_names[] = {
        "Hello",
        "World",
        "Hello World",
        "C",
        "is",
        "awesome"
    };

    for (int i = 0; i < sizeof(tasks_names) / sizeof(char*); i++) {
        exec_task(tasks_names[i]);
    }

    wait_for_tasks();

    printf("All tasks completed\n");
    return 0;
}