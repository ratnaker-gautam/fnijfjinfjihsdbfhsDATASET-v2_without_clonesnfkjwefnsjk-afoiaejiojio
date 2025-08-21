//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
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
    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    char input[1024];
    while (fgets(input, sizeof(input), stdin)) {
        if (strncmp(input, "add ", 4) == 0) {
            char* pid_str = strtok(input, " ");
            int pid = atoi(pid_str);
            char* command_str = strtok(NULL, " ");
            add_process(pid, command_str);
        } else if (strncmp(input, "remove ", 7) == 0) {
            char* pid_str = strtok(input, " ");
            int pid = atoi(pid_str);
            remove_process(pid);
        } else if (strncmp(input, "print ", 5) == 0) {
            print_processes();
        }
    }

    return 0;
}