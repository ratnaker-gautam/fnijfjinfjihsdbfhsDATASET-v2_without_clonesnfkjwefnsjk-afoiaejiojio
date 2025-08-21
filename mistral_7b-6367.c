//MISTRAL-7B DATASET v1.0 Category: Task Scheduler ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <fcntl.h>
#include <sys/wait.h>

#define MAX_TASKS 5
#define MAX_MSG_LEN 100
#define MSG_IN_PIPE [0]
#define MSG_OUT_PIPE [1]

int tasks[MAX_TASKS];
int task_count = 0;

void error_exit(const char *msg) {
    perror(msg);
    exit(1);
}

int create_task(const char *command) {
    pid_t pid;
    int status;
    int pipefd[2];

    if (pipe(pipefd) < 0)
        error_exit("pipe()");

    pid = fork();

    if (pid < 0)
        error_exit("fork()");

    if (pid > 0) { // Parent process
        close(pipefd[0]);
        tasks[task_count++] = pid;

        if (write(pipefd[1], command, strlen(command)) < 0)
            error_exit("write()");

        close(pipefd[1]);
    } else { // Child process
        close(pipefd[1]);

        dup2(pipefd[0], STDIN_FILENO);
        close(pipefd[0]);

        if (execvp(command, (char*const*)&command) < 0)
            error_exit("execvp()");
    }

    waitpid(pid, &status, 0);

    return WEXITSTATUS(status);
}

void print_tasks() {
    for (int i = 0; i < task_count; ++i) {
        printf("Task %d: %d\n", i, tasks[i]);
    }
}

int main() {
    char *commands[MAX_TASKS] = {
        "sleep 1; echo 'Task 1 done.'",
        "sleep 2; echo 'Task 2 done.'",
        "sleep 3; echo 'Task 3 done.'",
        "sleep 4; echo 'Task 4 done.'",
        "sleep 5; echo 'Task 5 done.'"
    };

    for (int i = 0; i < MAX_TASKS; ++i) {
        int exit_status = create_task(commands[i]);
        printf("Task %d exited with status %d\n", i, exit_status);
    }

    print_tasks();

    for (int i = 0; i < task_count; ++i) {
        waitpid(tasks[i], NULL, 0);
    }

    printf("\nAll tasks completed.\n");

    return 0;
}