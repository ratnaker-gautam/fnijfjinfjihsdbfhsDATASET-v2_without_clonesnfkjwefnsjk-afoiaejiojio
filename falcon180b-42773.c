//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
#include <string.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 256

typedef struct process {
    pid_t pid;
    int status;
    char command[MAX_COMMAND_LENGTH];
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        for (int i = 0; i < num_processes; i++) {
            if (processes[i].pid == -1) {
                break;
            }
            if (processes[i].pid == waitpid(-1, &processes[i].status, WNOHANG)) {
                printf("Process %d (%s) exited with status %d\n", processes[i].pid, processes[i].command, processes[i].status);
                processes[i].pid = -1;
                num_processes--;
                break;
            }
        }
    }
}

int launch_process(char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Maximum number of processes reached\n");
        return -1;
    }

    int pid = fork();
    if (pid == 0) {
        if (execvp(command, NULL) == -1) {
            printf("Error executing command %s\n", command);
            exit(1);
        }
    } else if (pid < 0) {
        printf("Error forking process\n");
        return -1;
    } else {
        processes[num_processes].pid = pid;
        strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
        num_processes++;
        return pid;
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    char input[MAX_COMMAND_LENGTH];
    while (fgets(input, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        input[strcspn(input, "\n")] = '\0';
        launch_process(input);
    }

    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid!= -1) {
            waitpid(processes[i].pid, &processes[i].status, 0);
        }
    }

    return 0;
}