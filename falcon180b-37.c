//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <sys/ptrace.h>
#include <sys/user.h>
#include <errno.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024
#define MAX_ARGS 1024

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    char args[MAX_ARGS];
    int status;
};

void print_processes(struct process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%d: %s %s\n", processes[i].pid, processes[i].command, processes[i].args);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL) {
            if (strcmp(token, "Name:") == 0) {
                token = strtok(NULL, " ");
                strcpy(processes[num_processes].command, token);
            } else if (strcmp(token, "State:") == 0) {
                token = strtok(NULL, " ");
                processes[num_processes].status = atoi(token);
            }
        }
    }

    fclose(fp);

    while (1) {
        printf("Enter command to search for: ");
        fgets(line, MAX_COMMAND_LENGTH, stdin);
        line[strcspn(line, "\n")] = '\0';

        fp = fopen("/proc/self/status", "r");
        if (fp == NULL) {
            printf("Error: Failed to open /proc/self/status\n");
            exit(1);
        }

        while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
            token = strtok(line, " ");
            if (token!= NULL) {
                if (strcmp(token, "Name:") == 0) {
                    token = strtok(NULL, " ");
                    if (strcmp(token, line) == 0) {
                        printf("PID: %d\n", getpid());
                        printf("Command: %s\n", processes[num_processes].command);
                        printf("State: %d\n", processes[num_processes].status);
                    }
                }
            }
        }

        fclose(fp);
    }

    return 0;
}