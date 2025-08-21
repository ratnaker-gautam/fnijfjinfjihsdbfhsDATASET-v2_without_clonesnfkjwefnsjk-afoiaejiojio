//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int pid;
    int burst_time;
    int quantum;
    int waiting_time;
    int turnaround_time;
} Process;

int main() {
    srand(time(NULL)); // Initialize random seed
    Process processes[100];
    int num_processes = 10;
    int i;
    
    for (i = 0; i < num_processes; i++) {
        int burst_time = rand() % 100;
        int quantum = rand() % 100;
        processes[i].pid = i;
        processes[i].burst_time = burst_time;
        processes[i].quantum = quantum;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
    
    int current_time = 0;
    int next_time = 0;
    int num_finished = 0;
    
    while (num_finished < num_processes) {
        int current_process = -1;
        for (i = 0; i < num_processes; i++) {
            if (current_time >= processes[i].waiting_time && current_time <= processes[i].burst_time) {
                current_process = i;
                break;
            }
        }
        
        if (current_process == -1) {
            printf("No process to execute at time %d\n", current_time);
        } else {
            printf("Executing process %d (PID %d) at time %d\n", current_process, processes[current_process].pid, current_time);
            processes[current_process].waiting_time += current_time - processes[current_process].turnaround_time;
            processes[current_process].turnaround_time = current_time;
            
            if (current_time + processes[current_process].burst_time > next_time) {
                next_time += processes[current_process].burst_time;
            } else {
                next_time = current_time + processes[current_process].burst_time;
            }
            
            if (next_time > current_time + 100) {
                next_time = current_time + 100;
            }
            
            for (i = 0; i < num_processes; i++) {
                if (current_time >= processes[i].waiting_time && current_time <= processes[i].burst_time) {
                    processes[i].waiting_time += next_time - current_time;
                }
            }
            
            num_finished++;
        }
        
        current_time++;
    }
    
    for (i = 0; i < num_processes; i++) {
        printf("Process %d (PID %d):\n", i, processes[i].pid);
        printf("  Waiting time: %d\n", processes[i].waiting_time);
        printf("  Turnaround time: %d\n", processes[i].turnaround_time);
    }
    
    return 0;
}