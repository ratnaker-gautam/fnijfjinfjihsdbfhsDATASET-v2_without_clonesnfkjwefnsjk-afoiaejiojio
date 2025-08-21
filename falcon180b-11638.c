//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int memory_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int pid, int memory_usage) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].pid = pid;
    processes[num_processes].memory_usage = memory_usage;

    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memset(&processes[i], 0, sizeof(Process));
            num_processes--;
            break;
        }
    }
}

int get_process_index(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            return i;
        }
    }
    return -1;
}

void update_process_memory_usage(int pid, int memory_usage) {
    int index = get_process_index(pid);
    if (index == -1) {
        printf("Error: Process not found.\n");
        return;
    }

    processes[index].memory_usage = memory_usage;
}

void print_processes() {
    printf("Processes:\n");
    printf("--------------------\n");
    printf("PID\tName\tMemory Usage\n");
    printf("--------------------\n");

    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
    }
}

int main() {
    // Add some example processes
    add_process("Example Process 1", 1234, 56);
    add_process("Example Process 2", 5678, 78);

    while (1) {
        print_processes();
        sleep(5);
    }

    return 0;
}