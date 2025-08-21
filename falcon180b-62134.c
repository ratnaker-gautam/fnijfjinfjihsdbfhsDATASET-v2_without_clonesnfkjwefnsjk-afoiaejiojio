//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>

#define MAX_PROCESSES 100
#define BUFFER_SIZE 1024

typedef struct {
    pid_t pid;
    char command[BUFFER_SIZE];
    int status;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(pid_t pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    process_t* new_process = &processes[num_processes];
    new_process->pid = pid;
    strncpy(new_process->command, command, BUFFER_SIZE);
    new_process->status = 0;

    num_processes++;
}

void remove_process(int index) {
    if (index < 0 || index >= num_processes) {
        printf("Error: Invalid process index.\n");
        return;
    }

    num_processes--;
    for (int i = index; i < num_processes; i++) {
        processes[i] = processes[i+1];
    }
}

void print_processes() {
    printf("PID\tCommand\tStatus\n");
    for (int i = 0; i < num_processes; i++) {
        process_t* process = &processes[i];
        printf("%d\t%s\t%d\n", process->pid, process->command, process->status);
    }
}

int main() {
    char input[BUFFER_SIZE];

    while (1) {
        printf("Enter command: ");
        fgets(input, BUFFER_SIZE, stdin);

        char* token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            pid_t pid;
            char command[BUFFER_SIZE];
            sscanf(input, "add %d %s", &pid, command);
            add_process(pid, command);
        } else if (strcmp(token, "remove") == 0) {
            int index;
            sscanf(input, "remove %d", &index);
            remove_process(index);
        } else if (strcmp(token, "print") == 0) {
            print_processes();
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}