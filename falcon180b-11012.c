//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

struct process {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int status;
};

void read_processes(struct process *processes) {
    char procfile[MAX_PROCESS_NAME_LENGTH];
    snprintf(procfile, MAX_PROCESS_NAME_LENGTH, "/proc/%d/stat", getpid());
    FILE *fp = fopen(procfile, "r");

    if (fp == NULL) {
        printf("Error: Unable to open %s\n", procfile);
        exit(1);
    }

    char line[256];
    while (fgets(line, 256, fp)!= NULL) {
        char *token = strtok(line, " ");
        int i = 0;
        while (token!= NULL && i < MAX_PROCESSES) {
            if (i == 0) {
                processes[i].pid = atoi(token);
            } else if (i == 1) {
                strncpy(processes[i].name, token, MAX_PROCESS_NAME_LENGTH);
            }
            token = strtok(NULL, " ");
            i++;
        }
    }

    fclose(fp);
}

void print_processes(struct process *processes) {
    printf("PID\tName\tStatus\n");
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid > 0) {
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].status);
        }
    }
}

int main() {
    struct process processes[MAX_PROCESSES];

    read_processes(processes);

    int max_processes = 0;
    for (int i = 0; i < MAX_PROCESSES; i++) {
        if (processes[i].pid > 0) {
            max_processes++;
        }
    }

    printf("Total processes: %d\n", max_processes);

    print_processes(processes);

    return 0;
}