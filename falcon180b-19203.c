//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000

typedef struct {
    char name[16];
    int pid;
    int ram_usage;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        token = strtok(line, ":");
        while (token!= NULL) {
            if (strcmp(token, "VmSize") == 0) {
                processes[num_processes].ram_usage = atoi(strtok(NULL, " ")) / 1024;
                break;
            }
            token = strtok(NULL, ":");
        }
        strcpy(processes[num_processes].name, "self");
        processes[num_processes].pid = getpid();
        num_processes++;
    }

    fclose(fp);

    while (1) {
        system("clear");
        printf("Process Name\tPID\tRAM Usage (KB)\n");
        for (int i = 0; i < num_processes; i++) {
            printf("%-16s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
        }
        sleep(1);
    }

    return 0;
}