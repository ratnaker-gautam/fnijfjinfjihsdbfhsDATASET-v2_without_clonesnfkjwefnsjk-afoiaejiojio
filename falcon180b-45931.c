//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>

#define MAX_PROCESSES 50
#define MAX_COMMAND_LENGTH 80

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], (num_processes - i - 1) * sizeof(process_t));
            num_processes--;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input[MAX_COMMAND_LENGTH];

    while (1) {
        printf("Enter command to execute (or type 'list' to list processes):\n");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char* command = strtok(input, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "list") == 0) {
            print_processes();
        } else {
            pid_t child_pid = fork();

            if (child_pid == -1) {
                printf("Error: Failed to fork process.\n");
            } else if (child_pid == 0) {
                execlp(command, command, NULL);
                printf("Error: Failed to execute process.\n");
                exit(1);
            } else {
                add_process(child_pid, command);
            }
        }
    }

    return 0;
}