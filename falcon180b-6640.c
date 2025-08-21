//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[20];
    int pid;
    int memory;
} process;

int main() {
    int num_processes = 0;
    int i;
    process processes[MAX_PROCESSES];

    // Initialize process array
    for (i = 0; i < MAX_PROCESSES; i++) {
        strcpy(processes[i].name, "");
        processes[i].pid = 0;
        processes[i].memory = 0;
    }

    // Get list of running processes
    FILE *fp;
    char line[100];
    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Could not open /proc/self/status.\n");
        exit(1);
    }
    while (fgets(line, 100, fp)!= NULL) {
        if (strstr(line, "VmSize:")!= NULL) {
            int pid;
            char *p = strtok(line, " ");
            while ((p = strtok(NULL, " "))!= NULL) {
                if (p[0] == 'p') {
                    pid = atoi(p + 1);
                    break;
                }
            }
            num_processes++;
            strcpy(processes[num_processes - 1].name, line);
            processes[num_processes - 1].pid = pid;
            processes[num_processes - 1].memory = atoi(strtok(NULL, " "));
        }
    }

    fclose(fp);

    // Loop through processes and display memory usage
    printf("Process\tPID\tMemory (KB)\n");
    for (i = 0; i < num_processes; i++) {
        printf("%s\t%d\t%d\n", processes[i].name, processes[i].pid, processes[i].memory);
    }

    return 0;
}