//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_PROCESS 5
#define TIME_INTERVAL 100

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int time_slice;
    int state;
} Process;

Process processes[MAX_PROCESS];

void create_process(int pid, int arrival_time, int burst_time) {
    int i;
    for (i = 0; i < MAX_PROCESS; i++) {
        if (processes[i].pid == 0) {
            processes[i].pid = pid;
            processes[i].arrival_time = arrival_time;
            processes[i].burst_time = burst_time;
            processes[i].time_slice = TIME_INTERVAL;
            processes[i].state = 1;
            break;
        }
    }
}

void print_processes() {
    int i;
    for (i = 0; i < MAX_PROCESS; i++) {
        printf("PID : %d, Arrival Time : %d, Burst Time : %d, Time Slice : %d, State : %d\n", processes[i].pid, processes[i].arrival_time, processes[i].burst_time, processes[i].time_slice, processes[i].state);
    }
}

void run_process(int pid) {
    int i;
    int start_time;
    int remaining_time;
    int exit = 0;
    for (i = 0; i < MAX_PROCESS; i++) {
        if (processes[i].pid == pid) {
            start_time = processes[i].arrival_time;
            remaining_time = processes[i].burst_time;
            while (remaining_time > 0 &&!exit) {
                printf("PID : %d, Current Time : %d, Remaining Time : %d\n", pid, time(NULL), remaining_time);
                sleep(1);
                remaining_time -= 1;
            }
            processes[i].state = 0;
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    int i;
    int pid;
    int arrival_time;
    int burst_time;

    for (i = 0; i < MAX_PROCESS; i++) {
        processes[i].pid = 0;
        processes[i].arrival_time = 0;
        processes[i].burst_time = 0;
        processes[i].time_slice = TIME_INTERVAL;
        processes[i].state = 1;
    }

    for (i = 0; i < MAX_PROCESS; i++) {
        pid = rand() % 100;
        arrival_time = rand() % 100;
        burst_time = rand() % 100;
        create_process(pid, arrival_time, burst_time);
    }

    print_processes();

    while (1) {
        int highest_priority_process;
        int i;
        highest_priority_process = 0;
        for (i = 0; i < MAX_PROCESS; i++) {
            if (processes[i].state == 1 && processes[i].pid > highest_priority_process) {
                highest_priority_process = processes[i].pid;
            }
        }
        run_process(highest_priority_process);
    }

    return 0;
}