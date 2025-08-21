//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 20

typedef struct {
    int pid;
    char name[MAX_PROCESS_NAME_LENGTH];
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void add_process(Process *processes, int num_processes, char *name, int burst_time) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Too many processes\n");
        exit(1);
    }

    strncpy(processes[num_processes].name, name, MAX_PROCESS_NAME_LENGTH);
    processes[num_processes].pid = num_processes + 1;
    processes[num_processes].burst_time = burst_time;
    processes[num_processes].waiting_time = 0;
    processes[num_processes].turnaround_time = 0;

    num_processes++;
}

int compare_burst_time(const void *a, const void *b) {
    const Process *p1 = (const Process *)a;
    const Process *p2 = (const Process *)b;

    if (p1->burst_time < p2->burst_time) {
        return -1;
    } else if (p1->burst_time > p2->burst_time) {
        return 1;
    } else {
        return 0;
    }
}

void print_processes(Process *processes, int num_processes) {
    printf("Process ID\tName\tBurst Time\tWaiting Time\tTurnaround Time\n");

    for (int i = 0; i < num_processes; i++) {
        printf("%d\t%s\t%d\t%d\t%d\n", processes[i].pid, processes[i].name, processes[i].burst_time, processes[i].waiting_time, processes[i].turnaround_time);
    }
}

void execute_processes(Process *processes, int num_processes, int quantum) {
    int completed_processes = 0;
    int current_time = 0;

    while (completed_processes < num_processes) {
        qsort(processes, num_processes, sizeof(Process), compare_burst_time);

        for (int i = 0; i < num_processes; i++) {
            if (processes[i].burst_time > current_time) {
                break;
            }

            if (processes[i].burst_time <= quantum) {
                processes[i].burst_time = 0;
                completed_processes++;
            } else {
                processes[i].burst_time -= quantum;
                current_time += quantum;
            }
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    int num_processes = 0;

    add_process(processes, num_processes, "Process 1", 5);
    add_process(processes, num_processes, "Process 2", 3);
    add_process(processes, num_processes, "Process 3", 8);

    print_processes(processes, num_processes);

    execute_processes(processes, num_processes, 2);

    print_processes(processes, num_processes);

    return 0;
}