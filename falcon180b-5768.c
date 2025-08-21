//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    unsigned int ram_usage;
} Process;

int get_processes(Process *processes, int max_processes) {
    FILE *fp;
    char line[1024];
    char *token;
    int count = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error opening /proc/self/status\n");
        return -1;
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (count >= max_processes) {
            break;
        }

        token = strtok(line, ":");
        if (token == NULL) {
            continue;
        }

        if (strcmp(token, "VmSize") == 0) {
            token = strtok(NULL, " ");
            processes[count].ram_usage = atoi(token);
            token = strtok(NULL, " ");
            strncpy(processes[count].name, token, MAX_PROCESS_NAME_LENGTH - 1);
            processes[count].name[MAX_PROCESS_NAME_LENGTH - 1] = '\0';
            processes[count].pid = getpid();
            count++;
        }
    }

    fclose(fp);
    return count;
}

void print_processes(Process *processes, int count) {
    printf("PID\tName\tRAM Usage\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t%s\t%d KB\n", processes[i].pid, processes[i].name, processes[i].ram_usage / 1024);
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int count;

    count = get_processes(processes, MAX_PROCESSES);
    if (count > 0) {
        print_processes(processes, count);
    } else {
        printf("No processes found\n");
    }

    return 0;
}