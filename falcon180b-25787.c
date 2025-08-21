//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

struct process {
    char name[16];
    int pid;
    int memory;
};

struct process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int pid, int memory) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Maximum number of processes reached!\n");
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
            memmove(&processes[i], &processes[i+1], sizeof(struct process) * (num_processes - i));
            break;
        }
    }
}

void update_process_memory(int pid, int new_memory) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory = new_memory;
            break;
        }
    }
}

void print_processes() {
    int i;
    printf("Process ID\tProcess Name\tMemory Usage\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d KB\n", processes[i].pid, processes[i].name, processes[i].memory / 1024);
    }
}

int main() {
    add_process("Chrome", 1234, 500);
    add_process("Firefox", 5678, 300);
    print_processes();
    remove_process(1234);
    update_process_memory(5678, 400);
    print_processes();
    return 0;
}