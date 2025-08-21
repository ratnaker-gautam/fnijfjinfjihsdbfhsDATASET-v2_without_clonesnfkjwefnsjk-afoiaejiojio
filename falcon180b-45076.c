//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 20
#define MAX_PROCESS_ARRAY 500
#define MAX_PROCESS_PRIORITY 100

#define MAX_PROCESS_WAIT_TIME 10

#define MAX_PROCESS_QUANTA 5

#define MAX_PROCESS_EXECUTION_TIME 100

#define MAX_PROCESS_TICKET 500

typedef struct {
    int id;
    char name[MAX_PROCESS_NAME];
    int priority;
    int waiting_time;
    int quantum;
    int execution_time;
    int ticket;
    int remaining_time;
} Process;

Process process_array[MAX_PROCESS_ARRAY];

int quantum = 2;
int current_time = 0;
int total_processes = 0;

void add_process(int id, char name[MAX_PROCESS_NAME], int priority, int execution_time) {
    if (total_processes >= MAX_PROCESSES) {
        printf("Error: maximum number of processes reached.\n");
        return;
    }

    Process* process = &process_array[total_processes];
    process->id = id;
    strcpy(process->name, name);
    process->priority = priority;
    process->execution_time = execution_time;
    process->ticket = current_time + process->execution_time;
    process->remaining_time = process->execution_time;
    process->waiting_time = 0;
    process->quantum = quantum;

    total_processes++;
}

void execute_processes() {
    while (total_processes > 0) {
        int shortest_remaining_time = MAX_PROCESS_EXECUTION_TIME;
        int shortest_process_index = -1;

        for (int i = 0; i < total_processes; i++) {
            if (process_array[i].remaining_time <= shortest_remaining_time &&
                process_array[i].remaining_time > 0) {
                shortest_remaining_time = process_array[i].remaining_time;
                shortest_process_index = i;
            }
        }

        if (shortest_process_index == -1) {
            current_time++;
        } else {
            Process* process = &process_array[shortest_process_index];

            if (process->remaining_time > quantum) {
                process->remaining_time -= quantum;
                current_time += quantum;
            } else {
                current_time += process->remaining_time;
                process->remaining_time = 0;
            }

            printf("Process %d (%s) completed at time %d.\n", process->id, process->name, current_time);

            remove_process(shortest_process_index);
        }
    }
}

void remove_process(int index) {
    total_processes--;

    for (int i = index; i < total_processes; i++) {
        Process* process = &process_array[i];
        process->ticket = process->ticket - process_array[index].ticket;
    }
}

int main() {
    add_process(1, "Process A", 1, 5);
    add_process(2, "Process B", 2, 3);
    add_process(3, "Process C", 3, 8);

    execute_processes();

    return 0;
}