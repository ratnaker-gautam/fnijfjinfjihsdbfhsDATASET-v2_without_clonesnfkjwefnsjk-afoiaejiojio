//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 80
#define MAX_ARGS_LENGTH 512
#define MAX_ARGS 50


typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int num_args;
    char args[MAX_ARGS][MAX_ARGS_LENGTH];
} Process;

void read_processes(Process *processes) {
    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    char *token;
    Process *current_process = processes;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: failed to open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strcpy(current_process->command, line + 6);
            current_process->num_args = 0;
        } else if (strncmp(line, "State:", 6) == 0) {
            continue;
        } else if (strncmp(line, "Args:", 5) == 0) {
            token = strtok(line + 6, " ");
            while (token!= NULL && current_process->num_args < MAX_ARGS) {
                strcpy(current_process->args[current_process->num_args], token);
                current_process->num_args++;
                token = strtok(NULL, " ");
            }
        } else if (strncmp(line, "Pid:", 4) == 0) {
            current_process->pid = atoi(line + 5);
            current_process++;
            if (current_process == processes + MAX_PROCESSES) {
                break;
            }
        }
    }

    fclose(fp);
}

void print_processes(Process *processes) {
    Process *current_process = processes;

    while (current_process->pid!= 0) {
        printf("PID: %d\n", current_process->pid);
        printf("Command: %s\n", current_process->command);
        printf("Arguments:\n");
        for (int i = 0; i < current_process->num_args; i++) {
            printf("  Argument %d: %s\n", i + 1, current_process->args[i]);
        }
        printf("\n");
        current_process++;
    }
}

int main() {
    Process processes[MAX_PROCESSES];

    read_processes(processes);
    print_processes(processes);

    return 0;
}