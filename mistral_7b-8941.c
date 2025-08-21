//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESS 5
#define TIME_QUANTUM 10

typedef struct {
    int pid;
    int burst_time;
    int remaining_time;
} Process;

void print_process_list(Process *process_list, int num_process) {
    printf("\nProcess ID | Burst Time | Remaining Time\n----------------------------------------");
    for (int i = 0; i < num_process; ++i) {
        printf("\n%d               %d               %d", process_list[i].pid, process_list[i].burst_time, process_list[i].remaining_time);
    }
}

int main() {
    srand(time(NULL));

    Process process_list[MAX_PROCESS];

    int num_process = 0;

    while (num_process < MAX_PROCESS) {
        process_list[num_process].pid = num_process + 1;
        process_list[num_process].burst_time = rand() % 50 + 1;
        process_list[num_process].remaining_time = process_list[num_process].burst_time;
        num_process++;
    }

    print_process_list(process_list, num_process);

    int current_time = 0;
    int time_slice = TIME_QUANTUM;
    int completed_process = 0;

    while (completed_process < num_process) {
        int index_of_smallest_remaining_time = -1;

        for (int i = 0; i < num_process; ++i) {
            if (process_list[i].remaining_time > 0 && process_list[i].remaining_time <= time_slice) {
                process_list[i].remaining_time = 0;
                completed_process++;

                if (completed_process < num_process) {
                    printf("\nProcess %d completed at time %d", process_list[i].pid, current_time);
                    printf("\n----------------------------------------\n");
                    print_process_list(process_list, num_process);

                    if (index_of_smallest_remaining_time == -1) {
                        index_of_smallest_remaining_time = i;
                    }
                }
            }
            else if (process_list[i].remaining_time > 0 && process_list[i].remaining_time > time_slice) {
                process_list[i].remaining_time -= time_slice;
            }
        }

        if (index_of_smallest_remaining_time != -1) {
            printf("\nTime %d: Process %d gets CPU slice\n", current_time, process_list[index_of_smallest_remaining_time].pid);
            current_time += time_slice;
        } else {
            printf("\nTime %d: No process to execute\n", current_time);
            current_time++;
        }
    }

    printf("\nAll processes completed.\n");

    return 0;
}