//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ENTRIES 1000
#define MAX_NAME_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    int pid;
    int ram_usage;
} Process;

int main() {
    int num_processes = 0;
    Process processes[MAX_ENTRIES];

    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: could not open /proc/self/status.\n");
        return 1;
    }

    char line[1024];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(processes[num_processes].name, line + 6, MAX_NAME_LEN - 1);
            processes[num_processes].name[MAX_NAME_LEN - 1] = '\0';
            num_processes++;
        } else if (strncmp(line, "Pid:", 4) == 0) {
            processes[num_processes - 1].pid = atoi(line + 5);
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            processes[num_processes - 1].ram_usage = atoi(line + 8) * 1024;
        }
    }

    fclose(fp);

    while (1) {
        int i;
        for (i = 0; i < num_processes; i++) {
            fprintf(stdout, "%-20s | PID: %d | RAM Usage: %d KB\n",
                    processes[i].name, processes[i].pid, processes[i].ram_usage);
        }

        fflush(stdout);
        sleep(5);
    }

    return 0;
}