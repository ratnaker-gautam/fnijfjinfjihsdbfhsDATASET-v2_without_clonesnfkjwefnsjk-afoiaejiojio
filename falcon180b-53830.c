//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 64

typedef struct {
    char name[MAX_PROCESS_NAME];
    int pid;
    int memory;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(char* name, int pid, int memory) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strcpy(processes[num_processes].name, name);
    processes[num_processes].pid = pid;
    processes[num_processes].memory = memory;

    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            memmove(&processes[i], &processes[i+1], sizeof(Process) * (num_processes - i - 1));
            break;
        }
    }
}

void update_process_memory(int pid, int memory) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory = memory;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    printf("---------------------\n");
    printf("ID\tName\tMemory\n");
    printf("---------------------\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory);
    }
}

int main() {
    add_process("Chrome", 1234, 500);
    add_process("Firefox", 5678, 300);
    add_process("Explorer", 9012, 100);

    while (1) {
        system("sleep 1");
        print_processes();
    }

    return 0;
}