//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define BUF_SIZE 1024

typedef struct {
    int pid;
    char name[16];
    int cpu_usage;
} Process;

void read_processes(Process* processes, int max_processes) {
    FILE* fp;
    char line[BUF_SIZE];
    char* token;
    int count = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/stat\n");
        exit(1);
    }

    while (fgets(line, BUF_SIZE, fp)!= NULL) {
        if (strncmp(line, "cpu", 3) == 0) {
            token = strtok(line, " ");
            while (token!= NULL) {
                if (count >= max_processes) {
                    break;
                }
                processes[count].pid = atoi(token);
                processes[count].cpu_usage = 0;
                strcpy(processes[count].name, "");
                count++;
                token = strtok(NULL, " ");
            }
        }
    }

    fclose(fp);
}

void update_cpu_usage(Process* processes, int num_processes) {
    FILE* fp;
    char line[BUF_SIZE];
    char* token;
    int i;

    for (i = 0; i < num_processes; i++) {
        sprintf(line, "/proc/%d/stat", processes[i].pid);
        fp = fopen(line, "r");
        if (fp!= NULL) {
            while (fgets(line, BUF_SIZE, fp)!= NULL) {
                if (strncmp(line, "cpu", 3) == 0) {
                    token = strtok(line, " ");
                    processes[i].cpu_usage = atoi(token) + processes[i].cpu_usage;
                    break;
                }
            }
            fclose(fp);
        }
    }
}

void print_processes(Process* processes, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].cpu_usage > 0) {
            printf("%-10d %-16s %d%%\n", processes[i].pid, processes[i].name, processes[i].cpu_usage);
        }
    }
}

int main() {
    Process processes[100];
    int num_processes = 0;
    int max_processes = 100;

    read_processes(processes, max_processes);
    num_processes = max_processes;

    while (1) {
        sleep(1);
        update_cpu_usage(processes, num_processes);
        print_processes(processes, num_processes);
    }

    return 0;
}