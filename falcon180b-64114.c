//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[20];
    int pid;
    int ram_usage;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];
    int total_ram_usage = 0;

    FILE *fp;
    char line[100];

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open file.\n");
        return 1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strstr(line, "VmSize")!= NULL) {
            char *token = strtok(line, " ");
            int ram_usage = atoi(token);

            strcpy(processes[num_processes].name, "self");
            processes[num_processes].pid = getpid();
            processes[num_processes].ram_usage = ram_usage;
            num_processes++;

            total_ram_usage += ram_usage;
        }
    }

    fclose(fp);

    printf("Process\tPID\tRAM Usage\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }

    printf("\nTotal RAM Usage: %d\n", total_ram_usage);

    return 0;
}