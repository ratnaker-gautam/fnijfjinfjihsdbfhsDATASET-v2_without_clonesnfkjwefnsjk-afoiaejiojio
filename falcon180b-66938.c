//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 100
#define QUANTUM 2

struct process {
    int pid;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void execute_processes(struct process processes[], int n) {
    int i, j, sum_bt = 0, sum_wt = 0, sum_tat = 0;
    int complete_count = 0;

    printf("\nGantt Chart:\n");
    printf("+----+");
    for (i = 0; i < n; i++) {
        printf("----+");
    }
    printf("\n");

    for (i = 0; i < n; i++) {
        if (processes[i].burst_time > 0) {
            printf("P%d", processes[i].pid);
            for (j = 0; j < processes[i].burst_time; j++) {
                printf("*");
                sum_bt += 1;
            }
            printf("\n");
        } else {
            printf("P%d", processes[i].pid);
            printf("\n");
        }
    }

    printf("\n\n");
    printf("Process ID\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (i = 0; i < n; i++) {
        printf("P%d\t\t%d\t\t%d\t\t%d\n", processes[i].pid, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    printf("\nAverage Turnaround Time: %.2f\n", (float)sum_tat / n);
    printf("Average Waiting Time: %.2f\n", (float)sum_wt / n);
    printf("Throughput: %.2f\n", (float)n / sum_bt);
}

void round_robin(struct process processes[], int n) {
    int i, j, temp, quantum_count = 0;
    struct process temp_process;

    for (i = 0; i < n; i++) {
        if (processes[i].burst_time > 0) {
            for (j = 0; j < processes[i].burst_time; j++) {
                if (quantum_count == QUANTUM) {
                    quantum_count = 0;
                    temp = i;
                    do {
                        i = (i + 1) % n;
                    } while (processes[i].burst_time == 0 && i!= temp);
                    if (i == temp) {
                        i = (i + 1) % n;
                    }
                    temp_process = processes[i];
                    processes[i] = processes[temp];
                    processes[temp] = temp_process;
                }
                execute_process(processes, i);
                quantum_count++;
            }
        } else {
            execute_process(processes, i);
        }
    }
}

void execute_process(struct process processes[], int i) {
    int j;
    for (j = 0; j < processes[i].burst_time; j++) {
        printf("*");
    }
    printf("\n");
}

int main() {
    int n, i;
    struct process processes[MAX];

    printf("Enter number of processes: ");
    scanf("%d", &n);

    printf("Enter process details:\n");
    for (i = 0; i < n; i++) {
        printf("For process %d:\n", i + 1);
        printf("Enter burst time: ");
        scanf("%d", &processes[i].burst_time);
    }

    round_robin(processes, n);

    return 0;
}