//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: complete
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<sys/time.h>
#include<sys/resource.h>

#define MAX_PROCESS 100
#define MAX_PRIORITY 100
#define MAX_TIME_QUANTUM 100

int process_count = 0;
int quantum = 2;
int current_process = 0;
int current_time = 0;
int priority_queue[MAX_PROCESS];
int burst_time[MAX_PROCESS];
int waiting_time[MAX_PROCESS];
int turnaround_time[MAX_PROCESS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < MAX_PROCESS; i++) {
        burst_time[i] = rand() % (MAX_TIME_QUANTUM + 1);
        priority_queue[i] = rand() % (MAX_PRIORITY + 1);
    }
}

void round_robin() {
    while (process_count > 0) {
        if (current_time >= burst_time[current_process]) {
            current_time += quantum;
            current_process = (current_process + 1) % process_count;
        } else {
            current_time++;
        }
    }
}

void priority_scheduling() {
    while (process_count > 0) {
        int max_priority = 0;
        int max_index = 0;
        for (int i = 0; i < process_count; i++) {
            if (priority_queue[i] > max_priority) {
                max_priority = priority_queue[i];
                max_index = i;
            }
        }
        if (max_index!= current_process) {
            current_process = max_index;
            current_time = 0;
        }
        if (current_time >= burst_time[current_process]) {
            current_time += quantum;
        } else {
            current_time++;
        }
    }
}

void shortest_job_first() {
    while (process_count > 0) {
        int min_burst = burst_time[current_process];
        int min_index = current_process;
        for (int i = 0; i < process_count; i++) {
            if (burst_time[i] < min_burst) {
                min_burst = burst_time[i];
                min_index = i;
            }
        }
        if (min_index!= current_process) {
            current_process = min_index;
            current_time = 0;
        }
        if (current_time >= burst_time[current_process]) {
            current_time += quantum;
        } else {
            current_time++;
        }
    }
}

int main() {
    init();
    int algorithm = rand() % 3;
    if (algorithm == 0) {
        round_robin();
    } else if (algorithm == 1) {
        priority_scheduling();
    } else {
        shortest_job_first();
    }
    for (int i = 0; i < process_count; i++) {
        printf("Process %d: Burst Time: %d, Waiting Time: %d, Turnaround Time: %d\n", i+1, burst_time[i], waiting_time[i], turnaround_time[i]);
    }
    return 0;
}