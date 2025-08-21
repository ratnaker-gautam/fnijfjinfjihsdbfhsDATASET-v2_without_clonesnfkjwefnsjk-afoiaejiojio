//Code Llama-13B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 10
#define MAX_CPU_CYCLES 100

typedef struct {
    int id;
    int arrival_time;
    int burst_time;
    int priority;
    int turnaround_time;
    int completion_time;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(int arrival_time, int burst_time, int priority) {
    Process p;
    p.id = num_processes;
    p.arrival_time = arrival_time;
    p.burst_time = burst_time;
    p.priority = priority;
    p.turnaround_time = 0;
    p.completion_time = 0;
    processes[num_processes] = p;
    num_processes++;
}

int total_turnaround_time = 0;
int total_completion_time = 0;

void run_process(Process* p) {
    int i;
    for (i = 0; i < p->burst_time; i++) {
        printf("Process %d is running\n", p->id);
        sleep(1);
    }
    p->completion_time = time(NULL);
    p->turnaround_time = p->completion_time - p->arrival_time;
    total_turnaround_time += p->turnaround_time;
    total_completion_time += p->completion_time;
}

void run_scheduler() {
    int i;
    int current_time = 0;
    while (num_processes > 0) {
        for (i = 0; i < num_processes; i++) {
            Process* p = &processes[i];
            if (p->arrival_time <= current_time) {
                run_process(p);
                num_processes--;
                break;
            }
        }
        current_time++;
    }
}

int main() {
    srand(time(NULL));
    add_process(0, 10, 3);
    add_process(1, 5, 2);
    add_process(2, 8, 1);
    add_process(3, 4, 4);
    add_process(4, 6, 3);
    add_process(5, 9, 2);
    add_process(6, 7, 1);
    add_process(7, 3, 4);
    add_process(8, 2, 3);
    add_process(9, 10, 2);
    run_scheduler();
    printf("Total Turnaround Time: %d\n", total_turnaround_time);
    printf("Total Completion Time: %d\n", total_completion_time);
    return 0;
}