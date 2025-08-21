//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int memory_usage;
} Process;

int num_processes = 0;
Process processes[MAX_PROCESSES];

void add_process(int pid, const char* name) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    Process* new_process = &processes[num_processes];
    new_process->pid = pid;
    strncpy(new_process->name, name, MAX_PROCESS_NAME_LENGTH);
    new_process->memory_usage = 0;

    num_processes++;
}

void update_process_memory_usage(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].memory_usage = get_process_memory_usage(pid);
            break;
        }
    }
}

int get_process_index(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            return i;
        }
    }

    return -1;
}

int get_process_memory_usage(int pid) {
    char filename[16];
    snprintf(filename, sizeof(filename), "/proc/%d/statm", pid);

    FILE* file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Failed to open %s.\n", filename);
        return -1;
    }

    int memory_usage = 0;
    if (fscanf(file, "%*d %*d %*d %*d %*d %d", &memory_usage)!= 1) {
        printf("Error: Failed to read memory usage from %s.\n", filename);
        fclose(file);
        return -1;
    }

    fclose(file);
    return memory_usage;
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%-6d %-20s %6d KB\n", processes[i].pid, processes[i].name, processes[i].memory_usage);
    }
}

int main() {
    add_process(getpid(), "Cyberpunk RAM Monitor");

    while (1) {
        print_processes();
        sleep(5);
    }

    return 0;
}