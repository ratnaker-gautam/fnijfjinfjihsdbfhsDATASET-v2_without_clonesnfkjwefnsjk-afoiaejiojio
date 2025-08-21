//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <errno.h>

#define MAX_PROCESSES 1024
#define MAX_PROC_NAME_LEN 1024

typedef struct {
    int pid;
    char name[MAX_PROC_NAME_LEN];
    int mem_usage;
} Process;

int get_processes(Process* procs, int* num_procs) {
    char buf[1024];
    FILE* fp;
    int count = 0;

    fp = fopen("/proc/self/status", "r");
    if (fp == NULL) {
        printf("Error: Failed to open /proc/self/status\n");
        return -1;
    }

    while (fgets(buf, sizeof(buf), fp)!= NULL) {
        if (strncmp(buf, "Name:", 5) == 0) {
            strcpy(procs[count].name, buf + 6);
        } else if (strncmp(buf, "VmSize:", 8) == 0) {
            procs[count].mem_usage = atoi(buf + 8);
        }
    }

    fclose(fp);

    *num_procs = count + 1;

    return 0;
}

void print_processes(Process* procs, int num_procs) {
    for (int i = 0; i < num_procs; i++) {
        printf("PID: %d\n", procs[i].pid);
        printf("Name: %s\n", procs[i].name);
        printf("Memory Usage: %d KB\n\n", procs[i].mem_usage);
    }
}

int main() {
    Process procs[MAX_PROCESSES];
    int num_procs;

    if (get_processes(procs, &num_procs)!= 0) {
        return -1;
    }

    print_processes(procs, num_procs);

    return 0;
}