//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#define MAX_PROC 10
typedef struct {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} process;
process p[MAX_PROC];
int n, i, j, q;
float avg_wt, avg_tat;
void generate_processes();
void calculate_avg();
void happy_schedule(int quantum);
int main() {
    generate_processes();
    printf("Enter the time quantum: ");
    scanf("%d", &q);
    happy_schedule(q);
    calculate_avg();
    return 0;
}
void generate_processes() {
    printf("Generating %d random processes...\n", MAX_PROC);
    for (i = 0; i < MAX_PROC; i++) {
        p[i].pid = i + 1;
        p[i].burst_time = rand() % 10 + 1;
        printf("Process %d generated with burst time %d\n", p[i].pid, p[i].burst_time);
    }
}
void calculate_avg() {
    int total_wt = 0, total_tat = 0;
    printf("\nProcess ID | Burst Time | Waiting Time | Turnaround Time\n");
    for (i = 0; i < MAX_PROC; i++) {
        p[i].waiting_time = 0;
        p[i].turnaround_time = p[i].burst_time;
        total_wt += p[i].waiting_time;
        total_tat += p[i].turnaround_time;
        printf("Process %d | %d          | %d           | %d\n", p[i].pid, p[i].burst_time, p[i].waiting_time, p[i].turnaround_time);
    }
    avg_wt = (float)total_wt / MAX_PROC;
    avg_tat = (float)total_tat / MAX_PROC;
    printf("\nAverage waiting time: %.2f\n", avg_wt);
    printf("Average turnaround time: %.2f\n", avg_tat);
}
void happy_schedule(int quantum) {
    int time = 0, count = 0;
    printf("\nHappy Scheduling Algorithm with quantum %d:\n", quantum);
    while (count < MAX_PROC) {
        for (i = 0; i < MAX_PROC; i++) {
            if (p[i].burst_time > 0) {
                if (p[i].burst_time <= quantum) {
                    time += p[i].burst_time;
                    p[i].burst_time = 0;
                    p[i].waiting_time = time - p[i].pid;
                    count++;
                    printf("Process %d completed in time %d\n", p[i].pid, time);
                } else {
                    p[i].burst_time -= quantum;
                    time += quantum;
                    printf("Process %d is running for quantum %d\n", p[i].pid, quantum);
                }
            }
        }
    }
}