//Falcon-180B DATASET v1.0 Category: System process viewer ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[16];
    int ppid;
    int state;
    int cpu_time;
    int memory;
} Process;

int main() {
    int i, j, count = 0;
    Process processes[MAX_PROCESSES];

    printf("Process Viewer\n");
    printf("================\n");

    FILE *fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(1);
    }

    char line[80];
    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(processes[count].name, line + 6, 15);
            processes[count].name[15] = '\0';
        } else if (strncmp(line, "Pid:", 4) == 0) {
            processes[count].pid = atoi(line + 5);
        } else if (strncmp(line, "PPid:", 5) == 0) {
            processes[count].ppid = atoi(line + 6);
        } else if (strncmp(line, "State:", 6) == 0) {
            processes[count].state = atoi(line + 7);
        } else if (strncmp(line, "CPU(s):", 8) == 0) {
            processes[count].cpu_time = atoi(line + 9);
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            processes[count].memory = atoi(line + 9) / 1024;
        }
        count++;
        if (count == MAX_PROCESSES) {
            break;
        }
    }

    fclose(fp);

    printf("Process ID\tProcess Name\tParent Process ID\tState\tCPU Time\tMemory\n");
    printf("--------------------------------------------------------\n");

    for (i = 0; i < count; i++) {
        printf("%-5d", processes[i].pid);
        printf("%-15s", processes[i].name);
        printf("%-5d", processes[i].ppid);
        printf("%-5d", processes[i].state);
        printf("%-5d", processes[i].cpu_time);
        printf("%-5d", processes[i].memory);
        printf("\n");
    }

    return 0;
}