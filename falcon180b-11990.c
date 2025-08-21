//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESS_NUM 100
#define MAX_PROCESS_NAME_LEN 20
#define MAX_PROCESS_MEMORY_LEN 10

typedef struct process {
    char name[MAX_PROCESS_NAME_LEN];
    int pid;
    int memory;
} Process;

int main() {
    Process processes[MAX_PROCESS_NUM];
    int num_processes = 0;
    int i;

    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                processes[num_processes].memory = atoi(strtok(NULL, " "));
                break;
            }
            token = strtok(NULL, ":");
        }
        num_processes++;
    }

    fclose(fp);

    printf("Process\tPID\tMemory (KB)\n");
    for (i = 0; i < num_processes; i++) {
        printf("%-20s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].memory);
    }

    return 0;
}