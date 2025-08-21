//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(int pid, char* command) {
    if (num_processes >= MAX_PROCESSES) {
        fprintf(stderr, "Error: Maximum number of processes reached.\n");
        exit(1);
    }

    process_t* new_process = &processes[num_processes];
    new_process->pid = pid;
    strncpy(new_process->command, command, MAX_COMMAND_LENGTH);
    num_processes++;
}

void print_processes() {
    printf("PID\tCommand\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    FILE* fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: Could not open /proc/self/status.\n");
        exit(1);
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            char* command = line + 6;
            int len = strlen(command);
            if (len >= MAX_COMMAND_LENGTH) {
                fprintf(stderr, "Error: Command too long.\n");
                exit(1);
            }

            add_process(getpid(), command);
        }
    }

    fclose(fp);

    print_processes();

    return 0;
}