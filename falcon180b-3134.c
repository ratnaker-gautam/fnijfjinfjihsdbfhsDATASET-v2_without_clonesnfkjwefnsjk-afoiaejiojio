//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int ram_usage;
} process_t;

process_t processes[MAX_PROCESSES];
int process_count = 0;

void add_process(int pid, char* name, int ram_usage) {
    if (process_count >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    process_t* new_process = &processes[process_count];
    new_process->pid = pid;
    strncpy(new_process->name, name, MAX_PROCESS_NAME_LENGTH);
    new_process->ram_usage = ram_usage;

    process_count++;
}

void update_process(int pid, int ram_usage) {
    int i;
    for (i = 0; i < process_count; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = ram_usage;
            break;
        }
    }
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < process_count; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i + 1], (process_count - i - 1) * sizeof(process_t));
            process_count--;
            break;
        }
    }
}

void print_processes() {
    printf("PID\tName\tRAM Usage\n");
    for (int i = 0; i < process_count; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

int main() {
    add_process(1, "init", 10);
    add_process(2, "bash", 20);
    add_process(3, "top", 30);

    print_processes();

    update_process(2, 25);

    print_processes();

    remove_process(3);

    print_processes();

    return 0;
}