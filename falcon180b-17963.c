//Falcon-180B DATASET v1.0 Category: RAM usage monitor ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 50

typedef struct process_t {
    char name[MAX_PROCESS_NAME_LENGTH];
    int pid;
    int ram_usage;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int pid) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes.\n");
        return;
    }
    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].pid = pid;
    processes[num_processes].ram_usage = 0;
    num_processes++;
}

void remove_process(int pid) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            for (int j = i; j < num_processes; j++) {
                processes[j] = processes[j+1];
            }
            break;
        }
    }
}

void update_ram_usage(int pid, int ram_usage) {
    for (int i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            processes[i].ram_usage = ram_usage;
            break;
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%s (%d) - %d KB\n", processes[i].name, processes[i].pid, processes[i].ram_usage);
    }
}

int main() {
    add_process("main", getpid());
    // Add more processes here
    while (true) {
        int ram_usage = 0;
        FILE* file = fopen("/proc/self/statm", "r");
        if (file == NULL) {
            printf("Error reading RAM usage.\n");
        } else {
            fscanf(file, "%d", &ram_usage);
            fclose(file);
        }
        update_ram_usage(getpid(), ram_usage);
        print_processes();
        sleep(1);
    }
    return 0;
}