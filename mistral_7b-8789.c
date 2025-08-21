//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MIN_BURST_TIME 1
#define MAX_BURST_TIME 10

typedef struct Process {
    int id;
    int burst_time;
    int arrival_time;
    int waiting_time;
    int turnaround_time;
} Process;

void generate_processes(Process processes[], int num_processes);
void print_processes(Process processes[], int num_processes);
void shannon_scheduling(Process processes[], int num_processes);

int main() {
    srand(time(NULL));
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    generate_processes(processes, MAX_PROCESSES);

    shannon_scheduling(processes, num_processes);

    print_processes(processes, num_processes);

    return 0;
}

void generate_processes(Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        processes[i].id = i + 1;
        processes[i].arrival_time = rand() % 10 + 1;
        processes[i].burst_time = rand() % (MAX_BURST_TIME - MIN_BURST_TIME + 1) + MIN_BURST_TIME;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

void print_processes(Process processes[], int num_processes) {
    printf("Process ID | Arrival Time | Burst Time | Waiting Time | Turnaround Time\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d | %d | %d | %d | %d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

void shannon_scheduling(Process processes[], int num_processes) {
    int current_time = 0;
    int selected_process;

    while (num_processes > 0) {
        selected_process = rand() % num_processes;

        if (current_time >= processes[selected_process].arrival_time) {
            if (processes[selected_process].burst_time > 0) {
                processes[selected_process].burst_time--;
                current_time++;
                processes[selected_process].waiting_time += current_time - processes[selected_process].arrival_time;
                processes[selected_process].turnaround_time = processes[selected_process].waiting_time + processes[selected_process].burst_time;
                num_processes--;
            } else {
                num_processes--;
            }
        } else {
            current_time++;
        }
    }
}