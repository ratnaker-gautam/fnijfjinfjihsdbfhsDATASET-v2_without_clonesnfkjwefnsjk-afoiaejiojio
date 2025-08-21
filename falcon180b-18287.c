//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <errno.h>
#include <sys/wait.h>
#include <signal.h>
#include <ctype.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 100

struct process {
    pid_t pid;
    char command[MAX_COMMAND_LENGTH];
};

void sigchld_handler(int signum) {
    while (waitpid(-1, NULL, WNOHANG) > 0) {
        printf("\nProcess %d terminated.\n", waitpid(-1, NULL, WNOHANG));
    }
}

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    signal(SIGCHLD, sigchld_handler);

    while (1) {
        printf("\nEnter a command to start a process or type 'list' to view running processes:\n");
        char input[MAX_COMMAND_LENGTH];
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        if (strcmp(input, "list") == 0) {
            for (int i = 0; i < num_processes; i++) {
                printf("%d: %s\n", processes[i].pid, processes[i].command);
            }
        } else {
            char *token = strtok(input, " ");
            if (token == NULL) {
                printf("Invalid command.\n");
                continue;
            }

            processes[num_processes].pid = fork();

            if (processes[num_processes].pid == -1) {
                printf("Failed to start process.\n");
            } else if (processes[num_processes].pid > 0) {
                num_processes++;
                strcpy(processes[num_processes - 1].command, input);
            } else {
                execlp("/bin/bash", "bash", "-c", input, NULL);
                exit(0);
            }
        }
    }

    return 0;
}