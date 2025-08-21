//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    int memory;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void init() {
    num_processes = 0;
    memset(processes, 0, sizeof(processes));
}

void add_process(int pid, const char *name, int memory) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME);
    processes[num_processes].pid = pid;
    processes[num_processes].memory = memory;

    num_processes++;
}

void print_processes() {
    printf("\nPID\tName\tMemory\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory);
    }
}

void update_process_memory(int pid, int memory) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory = memory;
            break;
        }
    }
}

int main() {
    init();

    int pid1 = 1234;
    char name1[] = "Process 1";
    int memory1 = 1024;

    int pid2 = 5678;
    char name2[] = "Process 2";
    int memory2 = 2048;

    add_process(pid1, name1, memory1);
    add_process(pid2, name2, memory2);

    print_processes();

    update_process_memory(pid1, 512);

    print_processes();

    return 0;
}