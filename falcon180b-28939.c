//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 100

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    int ram_usage;
} process_t;

int num_processes = 0;
process_t processes[MAX_PROCESSES];

void add_process(int pid, char* name, int ram_usage) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached!\n");
        return;
    }
    processes[num_processes].pid = pid;
    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME);
    processes[num_processes].ram_usage = ram_usage;
    num_processes++;
}

void update_ram_usage(int pid, int new_ram_usage) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = new_ram_usage;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d %s %d KB\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

int main() {
    add_process(1, "init", 100);
    add_process(2, "bash", 200);
    add_process(3, "chrome", 300);
    add_process(4, "firefox", 400);
    add_process(5, "vim", 50);

    print_processes();

    update_ram_usage(2, 250);
    update_ram_usage(4, 500);

    print_processes();

    return 0;
}