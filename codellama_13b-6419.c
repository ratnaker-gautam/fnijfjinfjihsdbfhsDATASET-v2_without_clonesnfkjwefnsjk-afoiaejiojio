//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: happy
// CPU Scheduling Algorithm: Happy Scheduling

#include <stdio.h>
#include <stdlib.h>

// Structure for a process
struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
    int remaining_time;
    int turnaround_time;
    int waiting_time;
};

// Function to print the process table
void print_process_table(struct Process *processes, int num_processes) {
    printf("Process Table:\n");
    printf("PID\tArrival Time\tBurst Time\tPriority\tRemaining Time\tTurnaround Time\tWaiting Time\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].priority, processes[i].remaining_time, processes[i].turnaround_time, processes[i].waiting_time);
    }
}

// Function to calculate the turnaround time and waiting time for a process
void calculate_turnaround_and_waiting_time(struct Process *processes, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        processes[i].turnaround_time = processes[i].burst_time + processes[i].arrival_time;
        processes[i].waiting_time = processes[i].turnaround_time - processes[i].burst_time;
    }
}

// Function to sort the processes based on their priority
void sort_processes_by_priority(struct Process *processes, int num_processes) {
    int i, j;
    for (i = 0; i < num_processes - 1; i++) {
        for (j = i + 1; j < num_processes; j++) {
            if (processes[i].priority > processes[j].priority) {
                struct Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

// Function to calculate the average waiting and turnaround time for the processes
void calculate_average_waiting_and_turnaround_time(struct Process *processes, int num_processes) {
    float total_waiting_time = 0.0;
    float total_turnaround_time = 0.0;
    for (int i = 0; i < num_processes; i++) {
        total_waiting_time += processes[i].waiting_time;
        total_turnaround_time += processes[i].turnaround_time;
    }
    float average_waiting_time = total_waiting_time / num_processes;
    float average_turnaround_time = total_turnaround_time / num_processes;
    printf("Average Waiting Time: %f\n", average_waiting_time);
    printf("Average Turnaround Time: %f\n", average_turnaround_time);
}

// Main function
int main() {
    // Define the number of processes
    int num_processes = 5;

    // Define the processes
    struct Process processes[num_processes];
    processes[0].pid = 1;
    processes[0].arrival_time = 0;
    processes[0].burst_time = 5;
    processes[0].priority = 3;
    processes[0].remaining_time = 5;
    processes[0].turnaround_time = 0;
    processes[0].waiting_time = 0;
    processes[1].pid = 2;
    processes[1].arrival_time = 1;
    processes[1].burst_time = 3;
    processes[1].priority = 1;
    processes[1].remaining_time = 3;
    processes[1].turnaround_time = 0;
    processes[1].waiting_time = 0;
    processes[2].pid = 3;
    processes[2].arrival_time = 2;
    processes[2].burst_time = 2;
    processes[2].priority = 2;
    processes[2].remaining_time = 2;
    processes[2].turnaround_time = 0;
    processes[2].waiting_time = 0;
    processes[3].pid = 4;
    processes[3].arrival_time = 3;
    processes[3].burst_time = 4;
    processes[3].priority = 4;
    processes[3].remaining_time = 4;
    processes[3].turnaround_time = 0;
    processes[3].waiting_time = 0;
    processes[4].pid = 5;
    processes[4].arrival_time = 4;
    processes[4].burst_time = 1;
    processes[4].priority = 5;
    processes[4].remaining_time = 1;
    processes[4].turnaround_time = 0;
    processes[4].waiting_time = 0;

    // Print the process table
    print_process_table(processes, num_processes);

    // Sort the processes based on their priority
    sort_processes_by_priority(processes, num_processes);

    // Calculate the turnaround time and waiting time for each process
    calculate_turnaround_and_waiting_time(processes, num_processes);

    // Calculate the average waiting and turnaround time for the processes
    calculate_average_waiting_and_turnaround_time(processes, num_processes);

    return 0;
}