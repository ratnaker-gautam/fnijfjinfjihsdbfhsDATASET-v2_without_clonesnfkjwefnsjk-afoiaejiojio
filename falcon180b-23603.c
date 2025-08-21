//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 100

typedef struct {
    char name[MAX_PROCESS_NAME];
    int pid;
    int priority;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* name, int pid, int priority) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }
    strcpy(processes[num_processes].name, name);
    processes[num_processes].pid = pid;
    processes[num_processes].priority = priority;
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            memmove(&processes[i], &processes[i+1], (num_processes - i - 1) * sizeof(Process));
            num_processes--;
            break;
        }
    }
}

void display_processes() {
    printf("Processes:\n");
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%s (PID %d, Priority %d)\n", processes[i].name, processes[i].pid, processes[i].priority);
    }
}

int main() {
    add_process("Bootloader", 1, 100);
    add_process("Kernel", 2, 200);
    add_process("Init", 3, 300);
    add_process("Shell", 4, 400);
    display_processes();
    remove_process(2);
    display_processes();
    return 0;
}