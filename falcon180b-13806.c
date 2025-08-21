//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024
#define TIMEOUT 5 // seconds

struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
};

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        printf("Process exited: %d\n", WEXITSTATUS(0));
    }
}

int main() {
    signal(SIGCHLD, sigchld_handler);

    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    while (1) {
        printf("\nEnter command to run or type 'list' to view processes:\n");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            for (int i = 0; i < num_processes; i++) {
                printf("%d: %s\n", processes[i].pid, processes[i].command);
            }
        } else {
            char *token = strtok(input, " ");
            processes[num_processes].pid = fork();

            if (processes[num_processes].pid == -1) {
                printf("Failed to fork process\n");
            } else if (processes[num_processes].pid == 0) {
                if (execvp(token, &token) == -1) {
                    printf("Failed to execute process\n");
                    exit(1);
                }
            } else {
                strcpy(processes[num_processes].command, input);
            }

            num_processes++;

            if (num_processes >= MAX_PROCESSES) {
                printf("Maximum number of processes reached\n");
            }
        }
    }

    return 0;
}