//Falcon2-11B DATASET v1.0 Category: System boot optimizer ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>

#define BUF_SIZE 512

int main()
{
    pid_t pid;
    char buf[BUF_SIZE];
    int status;

    pid = fork();

    if (pid == 0) {
        // Child process
        printf("Child process started with PID: %d\n", getpid());
        while (1) {
            read(0, buf, BUF_SIZE);
            if (strcmp(buf, "exit") == 0) {
                exit(0);
            } else {
                write(1, buf, strlen(buf));
            }
        }
    } else if (pid > 0) {
        // Parent process
        printf("Parent process started with PID: %d\n", getpid());
        while (1) {
            write(STDOUT_FILENO, "Please enter a command:", strlen("Please enter a command:"));
            write(STDOUT_FILENO, "\n", 1);
            read(STDIN_FILENO, buf, BUF_SIZE);
            if (strcmp(buf, "exit") == 0) {
                kill(pid, SIGKILL);
                printf("Parent process terminated child process with PID: %d\n", pid);
            } else {
                pid_t child = fork();
                if (child == 0) {
                    // Child process
                    printf("Child process started with PID: %d\n", getpid());
                    execvp(buf, &buf);
                } else if (child > 0) {
                    // Parent process
                    printf("Parent process started with PID: %d\n", getpid());
                    waitpid(child, &status, 0);
                    printf("Child process terminated with exit code: %d\n", WEXITSTATUS(status));
                }
            }
        }
    } else {
        // Error
        printf("Fork failed\n");
    }

    return 0;
}