//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        int i;
        for (i = 0; i < num_processes; i++) {
            if (processes[i].pid == -1) {
                break;
            }
            if (processes[i].pid == waitpid(-1, &processes[i].status, WNOHANG)) {
                printf("Process %d (%s) exited with status %d\n", processes[i].pid, processes[i].command, WEXITSTATUS(processes[i].status));
                processes[i].pid = -1;
                num_processes--;
                break;
            }
        }
    }
}

int launch_process(char *command) {
    pid_t pid;
    int status;

    if (num_processes >= MAX_PROCESSES) {
        printf("Too many processes running\n");
        return -1;
    }

    pid = fork();
    if (pid == -1) {
        perror("fork");
        return -1;
    } else if (pid == 0) {
        if (execvp(command, NULL) == -1) {
            perror("execvp");
            exit(1);
        }
    } else {
        processes[num_processes].pid = pid;
        strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
        processes[num_processes].status = 0;
        num_processes++;
        return 0;
    }

    return -1;
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    char input[MAX_COMMAND_LENGTH];
    while (1) {
        printf("Enter command to launch or type 'exit' to quit: ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "exit") == 0) {
            break;
        }

        launch_process(input);
    }

    return 0;
}