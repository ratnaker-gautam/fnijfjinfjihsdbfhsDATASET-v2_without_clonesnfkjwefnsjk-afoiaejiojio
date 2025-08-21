//Falcon-180B DATASET v1.0 Category: CPU usage monitor ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_PROCESSES 1024
#define MAX_PROCESS_NAME_LENGTH 16

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    float cpu_usage;
} Process;

void get_processes(Process processes[], int num_processes) {
    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen("/proc/stat", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/stat\n");
        exit(1);
    }

    fgets(line, sizeof(line), fp); // skip first line

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        if (token == NULL)
            continue;

        int i;
        for (i = 0; i < num_processes; i++) {
            if (strcmp(token, processes[i].name) == 0) {
                sscanf(line, "%s %d %f", processes[i].name, &processes[i].pid, &processes[i].cpu_usage);
                break;
            }
        }
    }

    fclose(fp);
}

void print_processes(Process processes[], int num_processes) {
    printf("Process\tPID\tCPU Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-16s\t%d\t%.2f%%\n", processes[i].name, processes[i].pid, processes[i].cpu_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    // Add processes to monitor
    strcpy(processes[num_processes].name, "init");
    num_processes++;

    strcpy(processes[num_processes].name, "bash");
    num_processes++;

    //...

    get_processes(processes, num_processes);

    while (1) {
        sleep(5); // Update every 5 seconds
        get_processes(processes, num_processes);
        print_processes(processes, num_processes);
    }

    return 0;
}