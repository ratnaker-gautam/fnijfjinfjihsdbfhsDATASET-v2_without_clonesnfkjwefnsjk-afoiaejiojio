//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 10
#define MAX_PROCESS_NAME 10
#define MAX_WAIT_TIME 100
#define MAX_TICK_TIME 10

typedef struct {
    int id;
    char name[MAX_PROCESS_NAME];
    int wait_time;
    int tick_time;
} Process;

void add_process(Process *processes, int num_processes, char *name, int wait_time, int tick_time) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].id == -1) {
            strncpy(processes[i].name, name, MAX_PROCESS_NAME);
            processes[i].wait_time = wait_time;
            processes[i].tick_time = tick_time;
            processes[i].id = i;
            return;
        }
    }
}

void print_processes(Process *processes, int num_processes) {
    int i;
    for (i = 0; i < num_processes; i++) {
        printf("%d: %s (%d)\n", processes[i].id, processes[i].name, processes[i].wait_time);
    }
}

void execute_process(Process *processes, int num_processes, int current_time) {
    int i;
    for (i = 0; i < num_processes; i++) {
        if (processes[i].id!= -1) {
            if (current_time >= processes[i].wait_time) {
                processes[i].wait_time -= current_time;
                current_time += processes[i].tick_time;
            } else {
                current_time = processes[i].wait_time;
            }
        }
    }
}

int main() {
    Process processes[MAX_PROCESS];
    int num_processes = 0;

    add_process(processes, num_processes, "A", 2, 3);
    add_process(processes, num_processes, "B", 1, 2);
    add_process(processes, num_processes, "C", 4, 1);

    print_processes(processes, num_processes);

    int current_time = 0;
    while (num_processes > 0) {
        execute_process(processes, num_processes, current_time);
        print_processes(processes, num_processes);
        current_time += MAX_TICK_TIME;
    }

    return 0;
}