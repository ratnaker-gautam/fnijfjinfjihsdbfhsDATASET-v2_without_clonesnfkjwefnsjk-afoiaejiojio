//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define MAX_COMMAND_LENGTH 1024

typedef struct {
    int pid;
    char command[MAX_COMMAND_LENGTH];
} process_t;

int main() {
    process_t processes[MAX_PROCESSES];
    int num_processes = 0;

    FILE *fp;
    char line[MAX_COMMAND_LENGTH];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, MAX_COMMAND_LENGTH, fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "Name:") == 0) {
            token = strtok(NULL, " ");
            strcpy(processes[num_processes].command, token);
        } else if (strcmp(token, "Pid:") == 0) {
            token = strtok(NULL, " ");
            processes[num_processes].pid = atoi(token);
            num_processes++;
        }
    }

    fclose(fp);

    printf("PID\tCOMMAND\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }

    return 0;
}