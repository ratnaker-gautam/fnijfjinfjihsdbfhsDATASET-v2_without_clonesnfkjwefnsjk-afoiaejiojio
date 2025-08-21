//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sys/resource.h>
#include <sys/time.h>
#include <unistd.h>

#define INTERVAL 1 // Time interval in seconds
#define PROCESS_COUNT 3 // Number of processes to monitor

struct process_info {
    char name[20];
    int pid;
    float cpu_usage;
};

void get_process_info(struct process_info *processes) {
    FILE *fp;
    char line[100];
    char *token;

    for (int i = 0; i < PROCESS_COUNT; i++) {
        sprintf(line, "ps -p %d -o %%cpu", processes[i].pid);
        fp = popen(line, "r");
        if (fp == NULL) {
            printf("Error: Failed to get CPU usage for process %d\n", processes[i].pid);
            exit(1);
        }
        fgets(line, sizeof(line), fp);
        pclose(fp);

        token = strtok(line, " ");
        processes[i].cpu_usage = atof(token);
    }
}

void print_process_info(struct process_info *processes) {
    for (int i = 0; i < PROCESS_COUNT; i++) {
        printf("%-20s %-10d %-10.2f%%\n", processes[i].name, processes[i].pid, processes[i].cpu_usage);
    }
}

int main() {
    struct process_info processes[PROCESS_COUNT];
    int i;

    for (i = 0; i < PROCESS_COUNT; i++) {
        sprintf(processes[i].name, "Process %d", i+1);
        processes[i].pid = getpid();
    }

    while (1) {
        get_process_info(processes);
        print_process_info(processes);
        sleep(INTERVAL);
    }

    return 0;
}