//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 1000
#define MAX_PROCESS_NAME_LENGTH 64

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
} Process;

Process processes[MAX_PROCESSES];
int num_processes;

void add_process(char* name, int priority) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Cannot add more processes.\n");
        return;
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].priority = priority;
    num_processes++;
}

void sort_processes() {
    for (int i = 0; i < num_processes-1; i++) {
        for (int j = i+1; j < num_processes; j++) {
            if (processes[j].priority > processes[i].priority) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

void run_processes() {
    for (int i = 0; i < num_processes; i++) {
        printf("Running process %s with priority %d.\n", processes[i].name, processes[i].priority);
    }
}

int main() {
    add_process("System", 0);
    add_process("User Interface", 1);
    add_process("File System", 2);
    add_process("Graphics", 3);
    add_process("Network", 4);
    add_process("Audio", 5);

    sort_processes();
    run_processes();

    return 0;
}