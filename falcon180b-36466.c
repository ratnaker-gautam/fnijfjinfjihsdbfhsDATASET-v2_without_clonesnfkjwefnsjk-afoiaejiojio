//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 10
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void launch_process(char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes running.\n");
        return;
    }

    int pid = fork();
    if (pid == -1) {
        printf("Error: Failed to fork process.\n");
        return;
    } else if (pid == 0) {
        execlp(command, command, NULL);
        perror("execlp");
        exit(1);
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char *token = strtok(input, " ");
        if (token == NULL)
            continue;

        if (strcmp(token, "launch") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Missing command to launch.\n");
                continue;
            }
            launch_process(token);
        } else if (strcmp(token, "kill") == 0) {
            token = strtok(NULL, " ");
            if (token == NULL) {
                printf("Error: Missing process ID to kill.\n");
                continue;
            }

            int pid = atoi(token);
            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == pid) {
                    kill(processes[i].pid, SIGKILL);
                    processes[i].pid = 0;
                    printf("Process %d killed.\n", pid);
                    break;
                }
            }
        } else if (strcmp(token, "list") == 0) {
            for (int i = 0; i < num_processes; i++) {
                if (processes[i].pid == 0)
                    break;

                printf("%d: %s\n", processes[i].pid, processes[i].command);
            }
        } else {
            system(input);
        }
    }

    return 0;
}