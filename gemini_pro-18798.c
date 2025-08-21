//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: recursive
#include <stdlib.h>
#include <stdio.h>

typedef struct Process {
    int id;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int waiting_time;
    int turnaround_time;
} Process;

void fcfs(Process *processes, int n) {
    int curr_time = 0;
    for (int i = 0; i < n; i++) {
        if (processes[i].arrival_time > curr_time) {
            curr_time = processes[i].arrival_time;
        }
        processes[i].waiting_time = curr_time - processes[i].arrival_time;
        curr_time += processes[i].burst_time;
        processes[i].turnaround_time = curr_time - processes[i].arrival_time;
    }
}

void sjf(Process *processes, int n) {
    int min_index = 0;
    int curr_time = 0;
    while (curr_time < processes[n-1].arrival_time + processes[n-1].burst_time) {
        min_index = -1;
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= curr_time && processes[i].remaining_time > 0) {
                if (min_index == -1 || processes[i].burst_time < processes[min_index].burst_time) {
                    min_index = i;
                }
            }
        }
        if (min_index != -1) {
            processes[min_index].remaining_time--;
            curr_time++;
        } else {
            curr_time++;
        }
    }
    for (int i = 0; i < n; i++) {
        processes[i].waiting_time = curr_time - processes[i].arrival_time - processes[i].burst_time;
        processes[i].turnaround_time = curr_time - processes[i].arrival_time;
    }
}

void rr(Process *processes, int n, int quantum) {
    int curr_time = 0;
    int queue[n];
    int head = 0;
    int tail = 0;
    while (curr_time < processes[n-1].arrival_time + processes[n-1].burst_time) {
        for (int i = 0; i < n; i++) {
            if (processes[i].arrival_time <= curr_time && processes[i].remaining_time > 0) {
                queue[tail++] = i;
            }
        }
        if(tail > head) { 
            int process = queue[head++];
            if (processes[process].remaining_time <= quantum) {
                curr_time += processes[process].remaining_time;
                processes[process].remaining_time = 0;
            } else {
                curr_time += quantum;
                processes[process].remaining_time -= quantum;
                tail++;
                queue[tail] = process;
            }
        } else {
            curr_time++;
        }
    }
    for (int i = 0; i < n; i++) {
        processes[i].waiting_time = curr_time - processes[i].arrival_time - processes[i].burst_time;
        processes[i].turnaround_time = curr_time - processes[i].arrival_time;
    }
}

int main() {
    int n;
    printf("Enter the number of processes: ");
    scanf("%d", &n);
    Process processes[n];
    for (int i = 0; i < n; i++) {
        processes[i].id = i+1;
        printf("Enter the arrival time of process %d: ", i+1);
        scanf("%d", &processes[i].arrival_time);
        printf("Enter the burst time of process %d: ", i+1);
        scanf("%d", &processes[i].burst_time);
        processes[i].remaining_time = processes[i].burst_time;
    }
    int choice;
    printf("Enter the scheduling algorithm (1-FCFS, 2-SJF, 3-RR): ");
    scanf("%d", &choice);
    switch (choice) {
        case 1:
            fcfs(processes, n);
            break;
        case 2:
            sjf(processes, n);
            break;
        case 3:
            int quantum;
            printf("Enter the time quantum: ");
            scanf("%d", &quantum);
            rr(processes, n, quantum);
            break;
        default:
            printf("Invalid choice");
            break;
    }
    printf("\nProcess\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < n; i++) {
        printf("%d\t\t%d\t\t\t%d\t\t\t%d\t\t\t%d\n", processes[i].id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
    return 0;
}