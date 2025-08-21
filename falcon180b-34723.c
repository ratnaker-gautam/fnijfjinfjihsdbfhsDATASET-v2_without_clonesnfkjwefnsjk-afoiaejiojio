//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SAMPLES 100

typedef struct {
    char name[20];
    int pid;
    int memory_usage;
} process;

void get_processes(process *procs) {
    FILE *fp;
    char line[1024];
    char name[20];
    int pid;
    int memory_usage;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: cannot open /proc/self/status\n");
        exit(1);
    }

    while (fgets(line, sizeof(line), fp)!= NULL) {
        if (strncmp(line, "Name:", 5) == 0) {
            strncpy(name, line + 6, sizeof(name) - 1);
            name[sizeof(name) - 1] = '\0';
        } else if (strncmp(line, "Pid:", 4) == 0) {
            pid = atoi(line + 5);
        } else if (strncmp(line, "VmSize:", 8) == 0) {
            memory_usage = atoi(line + 8) / 1024;
        }
    }

    procs[0].pid = getpid();
    strcpy(procs[0].name, name);
    procs[0].memory_usage = memory_usage;

    fclose(fp);
}

void print_processes(process *procs, int num_procs) {
    for (int i = 0; i < num_procs; i++) {
        printf("%-20s %-6d %-10d KB\n", procs[i].name, procs[i].pid, procs[i].memory_usage);
    }
}

int main() {
    process procs[MAX_SAMPLES];
    int num_procs = 0;

    while (1) {
        get_processes(procs);
        print_processes(procs, num_procs);

        sleep(5);
    }

    return 0;
}