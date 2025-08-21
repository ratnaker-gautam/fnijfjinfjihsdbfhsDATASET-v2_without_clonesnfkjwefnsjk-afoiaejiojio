//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100
#define MAX_NAME_LENGTH 50

typedef struct process {
    char name[MAX_NAME_LENGTH];
    int pid;
    int ppid;
    int state;
} Process;

void print_processes(Process *processes, int num_processes) {
    printf("PID\tPPID\tState\tName\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%d\t%d\t%s\n", processes[i].pid, processes[i].ppid, processes[i].state, processes[i].name);
    }
}

int main() {
    char proc_dir[100] = "/proc";
    char line[100];
    FILE *fp;
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    printf("Opening /proc directory...\n");
    fp = fopen(proc_dir, "r");
    if (fp == NULL) {
        printf("Error opening /proc directory.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (num_processes >= MAX_PROCESSES) {
            printf("Maximum number of processes reached.\n");
            break;
        }
        if (line[0] >= '0' && line[0] <= '9') {
            strcpy(processes[num_processes].name, line);
            processes[num_processes].pid = atoi(line);
            processes[num_processes].ppid = 0;
            processes[num_processes].state = 0;
            num_processes++;
        }
    }

    fclose(fp);

    printf("Number of processes: %d\n", num_processes);
    print_processes(processes, num_processes);

    return 0;
}