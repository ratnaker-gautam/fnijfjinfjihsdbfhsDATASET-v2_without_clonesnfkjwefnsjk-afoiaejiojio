//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100

typedef struct {
    int pid;
    char name[16];
    int ram_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* name, int ram_usage) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached!\n");
        return;
    }

    num_processes++;
    strncpy(processes[num_processes-1].name, name, 15);
    processes[num_processes-1].pid = pid;
    processes[num_processes-1].ram_usage = ram_usage;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            memmove(&processes[i], &processes[i+1], (num_processes-i-1)*sizeof(Process));
            break;
        }
    }
}

void update_process_ram_usage(int pid, int new_ram_usage) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = new_ram_usage;
            break;
        }
    }
}

void print_processes() {
    int i;
    printf("Processes:\n");
    for (i = 0; i < num_processes; i++) {
        printf("%d - %s (%d KB)\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        add_process(i, "Process", i*1024);
    }

    while (1) {
        system("sleep 1");
        print_processes();
    }

    return 0;
}