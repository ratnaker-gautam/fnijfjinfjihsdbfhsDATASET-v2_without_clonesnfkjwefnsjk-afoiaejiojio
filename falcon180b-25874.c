//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME_LENGTH 20
#define MAX_PRIORITY 10

typedef struct process {
    int id;
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void print_process(Process *process) {
    printf("ID: %d\n", process->id);
    printf("Name: %s\n", process->name);
    printf("Priority: %d\n", process->priority);
    printf("Burst Time: %d\n", process->burst_time);
    printf("Waiting Time: %d\n", process->waiting_time);
    printf("Turnaround Time: %d\n", process->turnaround_time);
}

void print_process_table(Process *process_table, int num_processes) {
    printf("Process Table:\n");
    for (int i = 0; i < num_processes; i++) {
        print_process(&process_table[i]);
    }
}

int compare_processes_by_priority(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;
    return p1->priority - p2->priority;
}

int main() {
    srand(time(NULL));
    Process process_table[MAX_PROCESSES];
    int num_processes = 0;

    // Add some surreal processes
    process_table[num_processes++] = (Process){.id = 1,.name = "Giraffe",.priority = rand() % MAX_PRIORITY + 1,.burst_time = rand() % 100};
    process_table[num_processes++] = (Process){.id = 2,.name = "Unicorn",.priority = rand() % MAX_PRIORITY + 1,.burst_time = rand() % 100};
    process_table[num_processes++] = (Process){.id = 3,.name = "Dragon",.priority = rand() % MAX_PRIORITY + 1,.burst_time = rand() % 100};

    // Sort the process table by priority
    qsort(process_table, num_processes, sizeof(Process), compare_processes_by_priority);

    // Print the process table
    print_process_table(process_table, num_processes);

    // Simulate the CPU scheduling algorithm
    int current_time = 0;
    int completed_processes = 0;
    while (completed_processes < num_processes) {
        // Find the next process to execute
        Process *next_process = NULL;
        for (int i = 0; i < num_processes; i++) {
            if (process_table[i].priority == 1 && process_table[i].waiting_time == 0) {
                next_process = &process_table[i];
                break;
            }
        }

        // Execute the next process
        if (next_process!= NULL) {
            current_time += next_process->burst_time;
            next_process->waiting_time = 0;
            next_process->turnaround_time = current_time - next_process->waiting_time;
            completed_processes++;
        } else {
            // No process found, idle the CPU
            current_time++;
        }
    }

    // Print the final process table
    print_process_table(process_table, num_processes);

    return 0;
}