//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    char name[16];
    int pid;
    int memory;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(const char *name, int pid, int memory) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, 15);
    processes[num_processes].pid = pid;
    processes[num_processes].memory = memory;

    num_processes++;
}

void remove_process(int pid) {
    int i;

    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;

            if (i < num_processes) {
                memmove(&processes[i], &processes[i + 1], sizeof(process_t) * (num_processes - i));
            }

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
    int i;

    for (i = 0; i < num_processes; i++) {
        printf("%-15s %d %d\n", processes[i].name, processes[i].pid, processes[i].memory);
    }
}

int main() {
    add_process("init", 1, 100);
    add_process("kernel", 0, 200);
    add_process("bash", 1234, 50);

    print_processes();

    remove_process(1234);

    print_processes();

    update_process_memory(1, 300);

    print_processes();

    return 0;
}