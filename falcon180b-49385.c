//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX 100

struct process {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void execute_processes(struct process processes[], int n) {
    int i, j, sum_wt = 0, sum_tat = 0, index = 0, completed_processes = 0;
    int quantum = 2;

    for (i = 0; i < n; i++) {
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }

    for (i = 0; i < n; i++) {
        if (processes[i].burst_time <= quantum) {
            execute_process(processes, i);
            completed_processes++;
        } else {
            for (j = 0; j < quantum; j++) {
                if (processes[i].burst_time > j) {
                    sum_wt += j;
                    processes[i].burst_time -= j;
                    processes[i].waiting_time += j;
                } else {
                    sum_wt += processes[i].burst_time;
                    processes[i].burst_time = 0;
                    completed_processes++;
                }
            }
        }
    }

    for (i = 0; i < n; i++) {
        processes[i].turnaround_time = processes[i].waiting_time + processes[i].burst_time;
        sum_tat += processes[i].turnaround_time;
    }

    printf("\nGantt Chart:\n");
    for (i = 0; i < n; i++) {
        printf("P%d ", processes[i].pid);
        for (j = 0; j < processes[i].burst_time; j++) {
            printf("* ");
        }
        printf("\n");
    }

    printf("\nAverage waiting time: %.2f\n", (float) sum_wt / n);
    printf("Average turnaround time: %.2f\n", (float) sum_tat / n);
}

void execute_process(struct process processes[], int index) {
    printf("Executing process P%d\n", processes[index].pid);
    sleep(processes[index].burst_time);
}

int main() {
    int i, n;
    struct process processes[MAX];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("\nEnter process details:\n");
    for (i = 0; i < n; i++) {
        printf("For process P%d:\n", i + 1);
        printf("Enter burst time: ");
        scanf("%d", &processes[i].burst_time);
    }

    execute_processes(processes, n);

    return 0;
}