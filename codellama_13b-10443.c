//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: interoperable
// CPU Scheduling Algorithms Example Program

#include <stdio.h>

struct process {
    int pid;
    int arrival_time;
    int burst_time;
    int priority;
};

void round_robin(struct process* processes, int n) {
    int total_time = 0;
    int current_time = 0;
    int quantum = 2;

    while (current_time < total_time) {
        for (int i = 0; i < n; i++) {
            struct process* p = &processes[i];
            if (p->arrival_time <= current_time) {
                if (p->burst_time > quantum) {
                    p->burst_time -= quantum;
                    current_time += quantum;
                } else {
                    current_time += p->burst_time;
                    p->burst_time = 0;
                }
            }
        }
    }
}

int main() {
    struct process processes[] = {
        {1, 0, 8, 5},
        {2, 1, 4, 3},
        {3, 2, 9, 1},
        {4, 3, 5, 4},
        {5, 4, 7, 2},
    };

    int n = sizeof(processes) / sizeof(struct process);
    round_robin(processes, n);

    for (int i = 0; i < n; i++) {
        struct process* p = &processes[i];
        printf("Process %d: Burst Time = %d\n", p->pid, p->burst_time);
    }

    return 0;
}