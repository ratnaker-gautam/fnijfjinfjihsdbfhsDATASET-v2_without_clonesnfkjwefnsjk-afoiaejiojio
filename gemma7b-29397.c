//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 10

struct process {
    int pid;
    char name[20];
    int burst_time;
    int remaining_time;
    int status;
};

void schedule_process(struct process *processes) {
    int i, j, quantum = 5;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].remaining_time = processes[i].burst_time;
        processes[i].status = 0;
    }

    while (!processes[0].status && processes[MAX_PROCESSES - 1].status) {
        for (j = 0; j < MAX_PROCESSES; j++) {
            if (processes[j].remaining_time > 0 && processes[j].status == 0) {
                processes[j].remaining_time -= quantum;
                processes[j].status = 1;
            }
        }

        for (i = 0; i < MAX_PROCESSES; i++) {
            if (processes[i].remaining_time == 0) {
                processes[i].status = 2;
            }
        }

        sleep(1);
    }
}

int main() {
    struct process processes[MAX_PROCESSES];

    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i + 1;
        processes[i].name[0] = 'A' + i;
        processes[i].burst_time = rand() % 5 + 1;
    }

    schedule_process(processes);

    return 0;
}