//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LEN];
    int memory_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LEN);
    processes[num_processes].memory_usage = 0;

    num_processes++;
}

int get_process_index(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            return i;
        }
    }

    return -1;
}

void update_process_memory_usage(int pid, int memory_usage) {
    int index = get_process_index(pid);

    if (index!= -1) {
        processes[index].memory_usage = memory_usage;
    }
}

void print_process_list() {
    printf("Process List:\n");
    printf("PID\tName\tMemory Usage\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
    }
}

int main() {
    add_process(1234, "my_process");

    update_process_memory_usage(1234, 1024);

    print_process_list();

    return 0;
}