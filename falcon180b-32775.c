//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 512

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process;

int num_processes = 0;
process *process_list = NULL;

void add_process(int pid, char *command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached\n");
        return;
    }

    process *new_process = (process *) malloc(sizeof(process));
    if (new_process == NULL) {
        printf("Error: Failed to allocate memory for new process\n");
        return;
    }

    new_process->pid = pid;
    strncpy(new_process->command, command, MAX_COMMAND_LENGTH);

    process_list[num_processes] = *new_process;
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (process_list[i].pid == pid) {
            free(process_list[i].command);
            num_processes--;

            for (; i < num_processes; i++) {
                process_list[i] = process_list[i+1];
            }

            return;
        }
    }
}

void print_processes() {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", process_list[i].pid, process_list[i].command);
    }
}

int main() {
    char buffer[MAX_COMMAND_LENGTH];
    while (fgets(buffer, MAX_COMMAND_LENGTH, stdin)!= NULL) {
        char *command = strtok(buffer, " ");
        if (command == NULL) {
            continue;
        }

        if (strcmp(command, "add") == 0) {
            int pid = atoi(strtok(NULL, " "));
            char *process_command = strtok(NULL, " ");
            add_process(pid, process_command);
        } else if (strcmp(command, "remove") == 0) {
            int pid = atoi(strtok(NULL, " "));
            remove_process(pid);
        } else if (strcmp(command, "list") == 0) {
            print_processes();
        }
    }

    return 0;
}