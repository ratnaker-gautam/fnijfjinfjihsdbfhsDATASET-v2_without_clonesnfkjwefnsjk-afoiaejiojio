//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000 // Maximum number of processes that can be monitored

typedef struct {
    int pid; // Process ID
    char name[16]; // Process name
    int ram_usage; // RAM usage in KB
} Process;

Process processes[MAX_PROCESSES]; // Array to store process information
int num_processes = 0; // Number of processes currently being monitored

void read_process_info(void) {
    FILE *fp;
    char line[1024];
    char *token;
    int i;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "VmSize") == 0) {
            token = strtok(NULL, " ");
            processes[num_processes].ram_usage = atoi(token) / 1024; // Convert from bytes to KB
        }
    }

    fclose(fp);
}

void print_process_info(void) {
    printf("Process ID\tProcess Name\tRAM Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

int main(void) {
    read_process_info();
    print_process_info();

    return 0;
}