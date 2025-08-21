//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[16];
    int pid;
    int ram_usage;
} process;

int main() {
    int num_processes = 0;
    process processes[MAX_PROCESSES];

    FILE *fp;
    char line[1024];
    char *token;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmSize:", 8) == 0) {
            token = strtok(line, " ");
            processes[num_processes].ram_usage = atoi(token) / 1024; // Convert to KB
            strncpy(processes[num_processes].name, "self", 16);
            processes[num_processes].pid = getpid();
            num_processes++;
        }
    }

    fclose(fp);

    while (1) {
        system("clear");

        printf("Process Name\tPID\tRAM Usage (KB)\n");

        for (int i = 0; i < num_processes; i++) {
            printf("%-16s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
        }

        fflush(stdout);
        sleep(1);
    }

    return 0;
}