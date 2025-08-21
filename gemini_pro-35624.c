//GEMINI-pro DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

typedef struct {
    uint32_t arrival_time;
    uint32_t burst_time;
} process;

typedef enum {
    FIFO,
    RR,
    SJF,
    SRTF
} scheduling_algorithm;

void print_gantt_chart(process *processes, uint32_t num_processes, scheduling_algorithm algorithm) {
    uint32_t current_time = 0;
    uint32_t remaining_time[num_processes];
    for (uint32_t i = 0; i < num_processes; i++) {
        remaining_time[i] = processes[i].burst_time;
    }

    printf("Gantt Chart for %s Scheduling Algorithm:\n", 
            algorithm == FIFO ? "FIFO" :
            algorithm == RR ? "Round Robin" :
            algorithm == SJF ? "Shortest Job First" : "Shortest Remaining Time First");
    printf("+---------+---------+---------+---------+\n");
    printf("| Process | Arrival | Burst   | Finish |\n");
    printf("+---------+---------+---------+---------+\n");
    while (num_processes > 0) {
        uint32_t min_remaining_time = UINT32_MAX;
        uint32_t next_process = -1;
        for (uint32_t i = 0; i < num_processes; i++) {
            if (processes[i].arrival_time <= current_time && remaining_time[i] > 0) {
                if (remaining_time[i] < min_remaining_time) {
                    min_remaining_time = remaining_time[i];
                    next_process = i;
                }
            }
        }

        if (next_process == -1) {
            current_time++;
            continue;
        }

        remaining_time[next_process]--;
        if (remaining_time[next_process] == 0) {
            num_processes--;
            printf("| P%u     | %u      | %u      | %u      |\n", 
                    next_process + 1,
                    processes[next_process].arrival_time,
                    processes[next_process].burst_time,
                    current_time);
            printf("+---------+---------+---------+---------+\n");
        }
        current_time++;
    }
}

int main() {
    process processes[] = {
        {0, 5},
        {1, 3},
        {2, 2},
        {3, 4},
        {4, 1}
    };
    uint32_t num_processes = sizeof(processes) / sizeof(process);

    print_gantt_chart(processes, num_processes, FIFO);
    print_gantt_chart(processes, num_processes, RR);
    print_gantt_chart(processes, num_processes, SJF);
    print_gantt_chart(processes, num_processes, SRTF);

    return 0;
}