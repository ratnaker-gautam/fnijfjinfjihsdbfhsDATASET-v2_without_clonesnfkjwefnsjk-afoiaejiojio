//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_PROCESSES 10
#define MAX_QUANTUM 3

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
};

void execute_process(struct process *process_list, int current_process) {
    printf("Executing process %d\n", current_process);
    fflush(stdout);
    sleep(process_list[current_process].burst_time);
}

int main() {
    struct process process_list[MAX_PROCESSES];
    int quantum = MAX_QUANTUM;
    int current_process = 0;
    int completed_processes = 0;
    int i;

    srand(time(NULL));

    for (i = 0; i < MAX_PROCESSES; i++) {
        process_list[i].id = i + 1;
        process_list[i].burst_time = rand() % 10 + 1;
        process_list[i].waiting_time = 0;
        process_list[i].turnaround_time = 0;
    }

    printf("Process ID\tBurst Time\n");
    for (i = 0; i < MAX_PROCESSES; i++) {
        printf("%d\t\t%d\n", process_list[i].id, process_list[i].burst_time);
    }

    while (completed_processes < MAX_PROCESSES) {
        execute_process(process_list, current_process);
        current_process = (current_process + 1) % MAX_PROCESSES;
        completed_processes++;
    }

    printf("Average waiting time: %.2f\n", (float)process_list[0].waiting_time / MAX_PROCESSES);
    printf("Average turnaround time: %.2f\n", (float)process_list[0].turnaround_time / MAX_PROCESSES);

    return 0;
}