//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <sys/statvfs.h>
#include <sys/time.h>
#include <unistd.h>

#define BUFFER_SIZE 1024
#define MAX_PROCESSES 1024

typedef struct {
    char name[16];
    int pid;
    int ram_usage;
} Process;

int get_processes(Process* processes, int max_processes) {
    FILE* fp;
    char line[BUFFER_SIZE];
    char* token;
    int count = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        return -1;
    }

    while (fgets(line, BUFFER_SIZE, fp)!= NULL) {
        token = strtok(line, ": ");
        if (token!= NULL && strcmp(token, "VmRSS") == 0) {
            sscanf(line, "%*s %d", &processes[count].ram_usage);
        }
        else if (token!= NULL && strcmp(token, "Name") == 0) {
            strncpy(processes[count].name, line + strlen("Name: "), 16);
        }
        else if (token!= NULL && strcmp(token, "Pid") == 0) {
            sscanf(line, "%*s %d", &processes[count].pid);
        }
        count++;
        if (count >= max_processes) {
            break;
        }
    }

    fclose(fp);
    return count;
}

void print_processes(Process* processes, int count) {
    for (int i = 0; i < count; i++) {
        printf("%-16s %5d %10d\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int count;

    count = get_processes(processes, MAX_PROCESSES);
    if (count < 0) {
        fprintf(stderr, "Error: Failed to get processes.\n");
        return 1;
    }

    print_processes(processes, count);

    return 0;
}