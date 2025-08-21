//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[16];
    int pid;
    int memory;
} process_t;

process_t processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int pid, int memory) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: process table is full\n");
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
            memmove(&processes[i], &processes[i+1], sizeof(process_t) * (num_processes - i - 1));
            num_processes--;
            return;
        }
    }

    printf("Error: process not found\n");
}

void update_process_memory(int pid, int memory) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory = memory;
            return;
        }
    }

    printf("Error: process not found\n");
}

void print_processes() {
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%-16s %d %d\n", processes[i].name, processes[i].pid, processes[i].memory);
    }
}

int main() {
    add_process("init", 1, 1024);
    add_process("bash", 2, 4096);
    add_process("vim", 3, 8192);

    print_processes();

    remove_process(2);

    print_processes();

    update_process_memory(3, 16384);

    print_processes();

    return 0;
}