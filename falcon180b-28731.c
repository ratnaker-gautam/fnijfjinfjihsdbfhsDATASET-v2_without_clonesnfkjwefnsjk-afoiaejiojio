//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000

typedef struct {
    int pid;
    char name[64];
    int memory;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    Process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->name, name, sizeof(process->name));
    process->memory = 0;

    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], (num_processes - i - 1) * sizeof(Process));
            num_processes--;
            break;
        }
    }
}

void update_memory(int pid, int memory) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory = memory;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tName\tMemory\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory);
    }
}

int main() {
    // Example usage
    add_process(1234, "chrome.exe");
    add_process(5678, "firefox.exe");
    add_process(9101, "explorer.exe");

    while (1) {
        print_processes();
        sleep(1);
    }

    return 0;
}