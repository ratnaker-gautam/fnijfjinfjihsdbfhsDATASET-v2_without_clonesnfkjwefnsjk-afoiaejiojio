//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[30];
    int pid;
    int mem_usage;
} Process;

void read_processes(Process *processes) {
    FILE *fp;
    char line[100];
    char *token;
    int i = 0;

    fp = fopen("/proc/self/status", "r");

    if (fp == NULL) {
        printf("Error: Could not open file /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, " ");
        while (token!= NULL) {
            if (strcmp(token, "VmSize:") == 0) {
                token = strtok(NULL, " ");
                processes[i].mem_usage = atoi(token);
            } else if (strcmp(token, "Name:") == 0) {
                token = strtok(NULL, " ");
                strcpy(processes[i].name, token);
            }
            token = strtok(NULL, " ");
        }
        i++;
    }

    fclose(fp);
}

void print_processes(Process *processes, int num_processes) {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%s (%d)\t%d KB\n", processes[i].name, processes[i].pid, processes[i].mem_usage / 1024);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    read_processes(processes);
    num_processes = sizeof(processes) / sizeof(Process);

    print_processes(processes, num_processes);

    return 0;
}