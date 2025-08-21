//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <time.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LEN 50

struct process {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int memory;
};

void get_processes(struct process *processes, int *num_processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int count = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= MAX_PROCESSES) {
            printf("Error: Too many processes\n");
            exit(1);
        }

        token = strtok(line, ": ");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "VmSize") == 0) {
            token = strtok(NULL, ": ");
            processes[count].memory = atoi(token) * 1024;
        } else if (strcmp(token, "Name") == 0) {
            strncpy(processes[count].name, line + strlen("Name="), MAX_PROCESS_NAME_LEN - 1);
        }

        count++;
    }

    fclose(fp);

    *num_processes = count;
}

int main() {
    int i, j;
    int num_processes;
    struct process processes[MAX_PROCESSES];
    time_t start_time;

    get_processes(processes, &num_processes);

    printf("Process ID\tProcess Name\tMemory Usage (KB)\n");

    start_time = time(NULL);
    while (1) {
        for (i = 0; i < num_processes; i++) {
            for (j = 0; j < num_processes; j++) {
                if (processes[i].memory < processes[j].memory) {
                    struct process temp = processes[i];
                    processes[i] = processes[j];
                    processes[j] = temp;
                }
            }
        }

        printf("\n");
        for (i = 0; i < num_processes; i++) {
            printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory);
        }

        fflush(stdout);
        usleep(100000);

        time_t current_time = time(NULL);
        if (current_time - start_time >= 5) {
            break;
        }
    }

    return 0;
}