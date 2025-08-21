//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 100

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    int memory;
} Process;

int main() {
    printf("Ada Lovelace's RAM Usage Monitor\n");

    FILE *fp;
    char line[1024];
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmSize:", 7) == 0) {
            char *token = strtok(line, " ");
            int memory = atoi(token);

            if (num_processes >= MAX_PROCESSES) {
                printf("Error: Maximum number of processes reached\n");
                exit(1);
            }

            processes[num_processes].pid = getpid();
            strncpy(processes[num_processes].name, "self", MAX_PROCESS_NAME);
            processes[num_processes].memory = memory;
            num_processes++;
        }
    }

    fclose(fp);

    fp = fopen("/proc/self/task/", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/task/\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "comm", 4) == 0) {
            char *token = strtok(line, " ");
            strncpy(processes[num_processes - 1].name, token, MAX_PROCESS_NAME);
        }
    }

    fclose(fp);

    printf("Process\t\tMemory Usage\n");
    printf("--------------------\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%s\t\t%d KB\n", processes[i].name, processes[i].memory / 1024);
    }

    return 0;
}