//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <limits.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <sys/wait.h>
#include <signal.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024
#define MAX_ARG_LENGTH 1024
#define MAX_ENV_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    char args[MAX_ARG_LENGTH];
    char env[MAX_ENV_LENGTH];
} process_t;

void print_process(process_t *process) {
    printf("PID: %d\n", process->pid);
    printf("Command: %s\n", process->command);
    printf("Args: %s\n", process->args);
    printf("Env: %s\n", process->env);
    printf("\n");
}

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    while (true) {
        printf("Enter command to search for processes (or type 'exit' to quit):\n");
        char command[MAX_COMMAND_LENGTH];
        fgets(command, MAX_COMMAND_LENGTH, stdin);
        if (strcmp(command, "exit") == 0) {
            break;
        }

        char *token = strtok(command, " ");
        while (token!= NULL) {
            if (strcmp(token, "PID") == 0) {
                printf("Enter PID to search for:\n");
                int pid;
                scanf("%d", &pid);
                for (int i = 0; i < num_processes; i++) {
                    if (processes[i].pid == pid) {
                        print_process(&processes[i]);
                    }
                }
            } else if (strcmp(token, "all") == 0) {
                for (int i = 0; i < num_processes; i++) {
                    print_process(&processes[i]);
                }
            } else {
                for (int i = 0; i < num_processes; i++) {
                    if (strstr(processes[i].command, token)!= NULL || strstr(processes[i].args, token)!= NULL || strstr(processes[i].env, token)!= NULL) {
                        print_process(&processes[i]);
                    }
                }
            }
            token = strtok(NULL, " ");
        }
    }

    return 0;
}