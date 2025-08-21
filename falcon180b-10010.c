//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PRIORITY 10
#define MAX_TIME_QUANTUM 5

struct process {
    int id;
    int burst_time;
    int waiting_time;
    int turnaround_time;
    int priority;
};

void generate_processes(struct process* p, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        p[i].id = i + 1;
        p[i].burst_time = rand() % 100;
        p[i].waiting_time = 0;
        p[i].turnaround_time = 0;
        p[i].priority = rand() % MAX_PRIORITY;
    }
}

int compare_priority(const void* a, const void* b) {
    struct process* p1 = (struct process*)a;
    struct process* p2 = (struct process*)b;
    return p1->priority - p2->priority;
}

void execute_processes(struct process* p, int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        p[i].waiting_time += p[i].burst_time;
        p[i].turnaround_time += p[i].burst_time;
        printf("Process %d executed\n", p[i].id);
    }
}

void print_results(struct process* p, int num_processes) {
    printf("Process ID\tBurst Time\tWaiting Time\tTurnaround Time\n");
    for (int i = 0; i < num_processes; i++) {
        printf("%d\t\t%d\t\t%d\t\t%d\n", p[i].id, p[i].burst_time, p[i].waiting_time, p[i].turnaround_time);
    }
}

int main() {
    srand(time(NULL));
    struct process processes[MAX_PROCESSES];
    int num_processes = rand() % MAX_PROCESSES + 1;
    generate_processes(processes, num_processes);
    qsort(processes, num_processes, sizeof(struct process), compare_priority);
    execute_processes(processes, num_processes);
    print_results(processes, num_processes);
    return 0;
}