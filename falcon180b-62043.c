//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[16];
    int ram_usage;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_PROCESSES];

    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "VmRSS:", 7) == 0) {
            int ram_usage = atoi(line + 7);
            num_processes++;
            processes[num_processes - 1].pid = getpid();
            strncpy(processes[num_processes - 1].name, "Main", 16);
            processes[num_processes - 1].ram_usage = ram_usage;
        } else if (strncmp(line, "Name:", 5) == 0) {
            char *name_start = line + 6;
            int name_len = strlen(name_start);
            if (name_len > 15) {
                name_len = 15;
            }
            strncpy(processes[num_processes - 1].name, name_start, name_len);
            processes[num_processes - 1].name[name_len] = '\0';
        }
    }

    fclose(fp);

    printf("Process ID\tName\tRAM Usage (KB)\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }

    return 0;
}