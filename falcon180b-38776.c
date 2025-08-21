//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <errno.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
};

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];

    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: failed to open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            token = strtok(line, ":");
            token = strtok(NULL, ":");
            strcpy(processes[num_processes].command, token);
        } else if (strncmp(line, "State:", 6) == 0) {
            token = strtok(line, ":");
            if (strcmp(token, "R") == 0) {
                processes[num_processes].pid = getpid();
                num_processes++;
            }
        }
    }

    fclose(fp);

    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }

    return 0;
}