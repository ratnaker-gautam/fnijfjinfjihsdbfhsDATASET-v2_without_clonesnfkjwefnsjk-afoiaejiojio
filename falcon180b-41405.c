//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1024

typedef struct process_info {
    int pid;
    char command[MAX_COMMAND_LENGTH];
    int status;
} process_info_t;

void print_process_info(process_info_t *process) {
    printf("PID: %d\n", process->pid);
    printf("Command: %s\n", process->command);
    printf("Status: %d\n\n", process->status);
}

int main() {
    int num_processes = 0;
    process_info_t processes[MAX_PROCESSES];

    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status\n");
        return 1;
    }

    char line[MAX_COMMAND_LENGTH];
    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            int len = strlen(line) - 5;
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0';
            }
            strcpy(processes[num_processes].command, line + 5);
        } else if (strncmp(line, "State:", 6) == 0) {
            int len = strlen(line) - 6;
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0';
            }
            processes[num_processes].status = atoi(line + 6);
        } else if (strncmp(line, "Pid:", 4) == 0) {
            int len = strlen(line) - 4;
            if (len > 0 && line[len - 1] == '\n') {
                line[len - 1] = '\0';
            }
            processes[num_processes].pid = atoi(line + 4);
            num_processes++;
        }
    }

    fclose(fp);

    if (num_processes == 0) {
        printf("No processes found\n");
        return 0;
    }

    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        print_process_info(&processes[i]);
    }

    return 0;
}