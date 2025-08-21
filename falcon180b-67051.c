//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NUM_PROCESSES 100
#define MAX_NAME_LENGTH 20

typedef struct {
    int pid;
    char name[MAX_NAME_LENGTH];
    int mem_usage;
} process_t;

int num_processes = 0;
process_t processes[MAX_NUM_PROCESSES];

void add_process(int pid, const char* name) {
    if (num_processes >= MAX_NUM_PROCESSES) {
        printf("Error: Maximum number of processes reached\n");
        return;
    }

    num_processes++;

    strncpy(processes[num_processes-1].name, name, MAX_NAME_LENGTH);
    processes[num_processes-1].pid = pid;
    processes[num_processes-1].mem_usage = 0;
}

void update_process_mem_usage(int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].mem_usage = 0;
        }
    }
}

void print_processes() {
    int i;

    printf("PID\tName\tMemory Usage\n");

    for (i = 0; i < num_processes; i++) {
        if (processes[i].mem_usage > 0) {
            printf("%d\t%s\t%d KB\n", processes[i].pid, processes[i].name, processes[i].mem_usage);
        }
    }
}

int main() {
    add_process(1, "init");
    add_process(2, "bash");

    while (1) {
        print_processes();
        sleep(5);
    }

    return 0;
}