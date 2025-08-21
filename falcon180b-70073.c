//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

struct process {
    char name[20];
    int pid;
    int memory;
};

int process_count = 0;
struct process processes[MAX_PROCESSES];

void add_process(char* name, int pid, int memory) {
    if (process_count >= MAX_PROCESSES) {
        printf("Maximum number of processes reached.\n");
        return;
    }

    strcpy(processes[process_count].name, name);
    processes[process_count].pid = pid;
    processes[process_count].memory = memory;

    process_count++;
}

void remove_process(int pid) {
    int i;

    for (i = 0; i < process_count; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], (process_count - i - 1) * sizeof(struct process));
            process_count--;
            break;
        }
    }
}

void update_process_memory(int pid, int memory) {
    int i;

    for (i = 0; i < process_count; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory = memory;
            break;
        }
    }
}

void display_processes() {
    printf("Processes:\n");
    printf("------------------------------------------------\n");
    printf("Name\t\tPID\t\tMemory\n");
    printf("------------------------------------------------\n");

    for (int i = 0; i < process_count; i++) {
        printf("%s\t\t%d\t\t%d\n", processes[i].name, processes[i].pid, processes[i].memory);
    }
}

int main() {
    // Example usage
    add_process("Firefox", 1234, 50);
    add_process("Chrome", 5678, 30);
    add_process("VS Code", 9012, 20);

    display_processes();

    remove_process(1234);

    update_process_memory(5678, 40);

    display_processes();

    return 0;
}