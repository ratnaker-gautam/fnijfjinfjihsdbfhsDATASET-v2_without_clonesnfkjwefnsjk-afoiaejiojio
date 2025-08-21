//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 100

struct process {
    int pid;
    char command[MAX_COMMAND_LENGTH];
};

int num_processes = 0;
struct process processes[MAX_PROCESSES];

void add_process(int pid, char *command) {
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
            num_processes--;
            memmove(&processes[i], &processes[i + 1], (num_processes - i) * sizeof(struct process));
            break;
        }
    }
}

void print_processes() {
    printf("PID\tCommand\n");
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\n", processes[i].pid, processes[i].command);
    }
}

int main() {
    FILE *fp;
    char line[100];
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status.\n");
        exit(1);
    }
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "Name:")!= NULL) {
            char *name = strtok(line, ":");
            name = strtok(NULL, ":");
            add_process(getpid(), name);
        }
    }
    fclose(fp);
    while (1) {
        print_processes();
        sleep(1);
    }
    return 0;
}