//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_SIZE 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_SIZE];
    int ram_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, char* name, int ram_usage) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    Process* process = &processes[num_processes];
    process->pid = pid;
    strncpy(process->name, name, MAX_PROCESS_NAME_SIZE);
    process->ram_usage = ram_usage;

    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], sizeof(Process) * (num_processes - i - 1));
            num_processes--;
            return;
        }
    }
}

void update_ram_usage(int pid, int ram_usage) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = ram_usage;
            return;
        }
    }
}

void print_process_list() {
    printf("Process list:\n");
    printf("--------------------\n");
    printf("PID | Name | RAM Usage\n");
    printf("--------------------\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%d | %s | %d\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

int main() {
    add_process(1, "FuturisticOS", 10000);
    add_process(2, "NanoBots", 5000);
    add_process(3, "QuantumAI", 20000);

    print_process_list();

    remove_process(2);

    print_process_list();

    update_ram_usage(1, 15000);

    print_process_list();

    return 0;
}