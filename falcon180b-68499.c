//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LEN 50
#define MAX_PROCESS_ID_LEN 10

typedef struct {
    char name[MAX_PROCESS_NAME_LEN];
    int id;
    int memory_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int id, int memory_usage) {
    if(num_processes >= MAX_PROCESSES) {
        printf("Error: maximum number of processes reached\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LEN);
    processes[num_processes].id = id;
    processes[num_processes].memory_usage = memory_usage;

    num_processes++;
}

void update_process_memory_usage(int id, int new_memory_usage) {
    for(int i = 0; i < num_processes; i++) {
        if(processes[i].id == id) {
            processes[i].memory_usage = new_memory_usage;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for(int i = 0; i < num_processes; i++) {
        printf("%d: %s (%d bytes)\n", processes[i].id, processes[i].name, processes[i].memory_usage);
    }
}

int main() {
    // Example usage
    add_process("Firefox", 1234, 5000000);
    add_process("Chrome", 5678, 3000000);
    add_process("Explorer", 9012, 2000000);

    print_processes();

    update_process_memory_usage(1234, 6000000);

    print_processes();

    return 0;
}