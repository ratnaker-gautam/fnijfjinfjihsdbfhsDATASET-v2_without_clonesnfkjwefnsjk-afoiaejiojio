//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCS 10
#define QANTUM 20
#define ARRIVAL_INTERVAL 10

typedef struct Process {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_burst_time;
} Process;

Process proc_array[MAX_PROCS];
int num_processes = 0;
int current_time = 0;
int current_pid = 0;

void add_process(int pid, int arrival_time, int burst_time) {
    if (num_processes >= MAX_PROCS) {
        printf("Error: Maximum number of processes reached.\n");
        return;
    }

    proc_array[num_processes].pid = pid;
    proc_array[num_processes].arrival_time = arrival_time;
    proc_array[num_processes].burst_time = burst_time;
    proc_array[num_processes].remaining_burst_time = burst_time;
    num_processes++;
}

void schedule() {
    int i;

    if (num_processes == 0) {
        printf("Error: No processes to schedule.\n");
        return;
    }

    for (i = 0; i < num_processes; i++) {
        if (proc_array[i].arrival_time <= current_time && proc_array[i].remaining_burst_time > 0) {
            current_pid = proc_array[i].pid;
            current_time += QANTUM;
            proc_array[i].remaining_burst_time -= QANTUM;
            break;
        }
    }

    if (proc_array[i].remaining_burst_time == 0) {
        printf("Process %d completed in %d time units.\n", current_pid, current_time - proc_array[i].arrival_time);
        num_processes--;
        for (int j = i; j < num_processes; j++) {
            proc_array[j].pid--;
        }
        i--;
    }
}

int main() {
    srand(time(NULL));

    add_process(1, rand() % 100, rand() % 100 + 50);
    add_process(2, rand() % 100, rand() % 100 + 30);
    add_process(3, rand() % 100, rand() % 100 + 70);

    while (num_processes > 0) {
        printf("Current time: %d\n", current_time);
        printf("Current process: %d\n", current_pid);
        schedule();
    }

    return 0;
}