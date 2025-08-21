//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>

#define MAX 5

struct process {
    int process_id;
    int arrival_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void calculate_waiting_time(struct process *p) {
    p->waiting_time = p->arrival_time - p->burst_time;
}

void calculate_turnaround_time(struct process *p) {
    p->turnaround_time = p->waiting_time + p->burst_time;
}

void round_robin(struct process *processes, int quantum) {
    int i = 0;
    int current_time = 0;
    int completed = 0;

    while (!completed) {
        for (i = 0; i < MAX; i++) {
            if (processes[i].arrival_time <= current_time && processes[i].burst_time > 0) {
                processes[i].burst_time--;
                current_time++;

                if (processes[i].burst_time == 0) {
                    completed = 1;
                    calculate_waiting_time(&processes[i]);
                    calculate_turnaround_time(&processes[i]);
                }
            }
        }

        current_time++;
    }
}

int main() {
    struct process processes[MAX] = {
        {1, 0, 5, 0, 0},
        {2, 2, 4, 0, 0},
        {3, 4, 3, 0, 0},
        {4, 6, 2, 0, 0},
        {5, 8, 1, 0, 0}
    };

    round_robin(processes, 2);

    printf("Process ID\tArrival Time\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < MAX; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\t\t%d\n", processes[i].process_id, processes[i].arrival_time, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }

    return 0;
}