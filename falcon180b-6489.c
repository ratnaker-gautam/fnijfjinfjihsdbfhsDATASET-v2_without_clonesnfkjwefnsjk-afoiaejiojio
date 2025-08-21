//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 50
#define MAX_MEMORY 1000000

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME];
    int memory;
} process;

process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int pid, char *name, int memory) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes!\n");
        return;
    }

    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            printf("Error: Process already exists!\n");
            return;
        }
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME);
    processes[num_processes].pid = pid;
    processes[num_processes].memory = memory;
    num_processes++;
}

void remove_process(int pid) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].pid == pid) {
            num_processes--;
            for (int j = i; j < num_processes; j++) {
                processes[j] = processes[j+1];
            }
            break;
        }
    }
}

void display_processes() {
    printf("Processes:\n");
    printf("PID\tName\tMemory\n");
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\n", processes[i].pid, processes[i].name, processes[i].memory);
    }
}

void main() {
    srand(time(NULL));
    add_process(rand() % 10000, "sherlock", rand() % MAX_MEMORY);
    add_process(rand() % 10000, "watson", rand() % MAX_MEMORY);
    display_processes();
    remove_process(rand() % 10000);
    display_processes();
}