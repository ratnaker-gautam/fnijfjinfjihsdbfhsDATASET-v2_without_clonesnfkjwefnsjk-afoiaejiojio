//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    process_t new_process;
    new_process.pid = pid;
    strncpy(new_process.command, command, MAX_COMMAND_LENGTH);
    processes[num_processes++] = new_process;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], sizeof(process_t) * (num_processes - i - 1));
            num_processes--;
            return;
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
        printf("> ");
        fgets(input, MAX_COMMAND_LENGTH, stdin);

        char* token = strtok(input, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "add") == 0) {
            int pid = atoi(strtok(NULL, " "));
            char* command = strtok(NULL, " ");
            add_process(pid, command);
        } else if (strcmp(token, "remove") == 0) {
            int pid = atoi(strtok(NULL, " "));
            remove_process(pid);
        } else if (strcmp(token, "list") == 0) {
            print_processes();
        } else {
            printf("Invalid command.\n");
        }
    }

    return 0;
}