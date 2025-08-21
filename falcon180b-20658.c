//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <sys/wait.h>
#include <signal.h>
#include <sys/time.h>
#include <sys/resource.h>

#define MAX_PROCESSES 1024

struct process {
    int pid;
    char name[16];
    int cpu_time;
    int memory;
};

void update_processes(struct process *processes, int num_processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error opening /proc/stat\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token!= NULL) {
            if (strcmp(token, "cpu") == 0) {
                token = strtok(NULL, " ");
                if (token!= NULL) {
                    sscanf(token, "%d", &processes[i].cpu_time);
                }
            } else if (strcmp(token, "mem") == 0) {
                token = strtok(NULL, " ");
                if (token!= NULL) {
                    sscanf(token, "%d", &processes[i].memory);
                }
            }
        }
    }

    fclose(fp);
}

void sort_processes(struct process *processes, int num_processes) {
    int i, j;
    struct process temp;

    for (i = 0; i < num_processes - 1; i++) {
        for (j = i + 1; j < num_processes; j++) {
            if (processes[j].cpu_time > processes[i].cpu_time) {
                temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

void print_processes(struct process *processes, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%-15s %-10d %-10d\n", processes[i].name, processes[i].cpu_time, processes[i].memory);
    }
}

int main() {
    int num_processes = 0;
    struct process processes[MAX_PROCESSES];
    pid_t pid;
    int status;
    int i = 0;

    while (num_processes < MAX_PROCESSES) {
        pid = waitpid(-1, &status, WNOHANG);
        if (pid > 0) {
            if (num_processes >= MAX_PROCESSES) {
                printf("Maximum number of processes reached\n");
                break;
            }

            processes[num_processes].pid = pid;
            sprintf(processes[num_processes].name, "Process %d", num_processes + 1);
            num_processes++;
        }
    }

    update_processes(processes, num_processes);
    sort_processes(processes, num_processes);
    print_processes(processes, num_processes);

    return 0;
}