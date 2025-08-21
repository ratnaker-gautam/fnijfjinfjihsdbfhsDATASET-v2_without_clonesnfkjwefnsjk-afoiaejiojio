//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/wait.h>
#include <string.h>
#include <ctype.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_COMMAND_LENGTH 1024
#define MAX_PROCESSES 1024
#define BUFFER_SIZE 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    processes[num_processes].pid = pid;
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i + 1], (num_processes - i - 1) * sizeof(process_t));
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d: %s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input[BUFFER_SIZE];
    while (1) {
        printf("> ");
        fgets(input, BUFFER_SIZE, stdin);

        char *command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "list") == 0) {
            print_processes();
        } else if (strcmp(command, "kill") == 0) {
            int pid;
            char *endptr;
            pid = strtol(strtok(NULL, " "), &endptr, 10);

            remove_process(pid);
        } else if (strcmp(command, "exit") == 0) {
            break;
        } else {
            pid_t child_pid = fork();

            if (child_pid == -1) {
                printf("Error: Fork failed.\n");
            } else if (child_pid == 0) {
                char *args[3];
                args[0] = strtok(NULL, " ");
                args[1] = NULL;

                execvp(args[0], args);
                printf("Error: Execvp failed.\n");
                exit(1);
            } else {
                add_process(child_pid, input);
            }
        }
    }

    return 0;
}