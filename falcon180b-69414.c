//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <sys/time.h>
#include <sys/resource.h>
#include <unistd.h>
#include <string.h>

#define MAX_PROCESSES 1024
#define DELTA_TIME 1

struct process_info {
    int pid;
    char name[16];
    int cpu_percentage;
};

void get_process_info(struct process_info *processes, int num_processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int i = 0;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/stat\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "cpu ", 4) == 0) {
            token = strtok(line, " ");
            while (token!= NULL) {
                processes[i].cpu_percentage = atoi(token);
                token = strtok(NULL, " ");
                i++;
            }
        }
    }

    fclose(fp);
}

void print_process_info(struct process_info *processes, int num_processes) {
    printf("+----+----------------+----------+\n");
    printf("| PID | Name            | CPU %    |\n");
    printf("+----+----------------+----------+\n");

    for (int i = 0; i < num_processes; i++) {
        printf("| %4d | %-14s | %6d %% |\n", processes[i].pid, processes[i].name, processes[i].cpu_percentage);
    }

    printf("+----+----------------+----------+\n");
}

int main() {
    struct process_info processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        get_process_info(processes, num_processes);

        sleep(DELTA_TIME);
    }

    print_process_info(processes, num_processes);

    return 0;
}