//Falcon-180B DATASET v1.0 Category: System administration ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>

#define MAX_LINE_LENGTH 1024

// Function to print the child's output to the parent's stdout
void print_child_output(int fd) {
    char buffer[MAX_LINE_LENGTH];
    while (read(fd, buffer, MAX_LINE_LENGTH) > 0) {
        printf("%s", buffer);
    }
}

// Function to handle SIGCHLD signals
void handle_sigchld(int signum) {
    int status;
    int pid = waitpid(-1, &status, WNOHANG);
    if (pid > 0) {
        if (WIFEXITED(status)) {
            printf("Child exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child terminated by signal %d\n", WTERMSIG(status));
        } else {
            printf("Child terminated abnormally\n");
        }
    }
}

// Function to launch a child process
void launch_child(char* command) {
    pid_t child_pid = fork();
    if (child_pid == -1) {
        printf("Error forking child process\n");
        exit(1);
    } else if (child_pid == 0) {
        execlp(command, command, NULL);
        printf("Error executing child process\n");
        exit(1);
    } else {
        int status;
        waitpid(child_pid, &status, 0);
        if (WIFEXITED(status)) {
            printf("Child exited with status %d\n", WEXITSTATUS(status));
        } else if (WIFSIGNALED(status)) {
            printf("Child terminated by signal %d\n", WTERMSIG(status));
        } else {
            printf("Child terminated abnormally\n");
        }
    }
}

int main() {
    signal(SIGCHLD, handle_sigchld);
    while (1) {
        printf("Enter command to launch: ");
        char command[MAX_LINE_LENGTH];
        fgets(command, MAX_LINE_LENGTH, stdin);
        command[strcspn(command, "\n")] = '\0';
        launch_child(command);
    }
    return 0;
}