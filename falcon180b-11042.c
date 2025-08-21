//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 32
#define MAX_PROCESS_NAME_LENGTH 64

typedef struct process {
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
    int start_time;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void init_processes(Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        strcpy(processes[i].name, "Process ");
        char num_str[3];
        sprintf(num_str, "%d", i + 1);
        strcat(processes[i].name, num_str);
        processes[i].priority = i + 1;
        processes[i].start_time = 0;
        processes[i].burst_time = rand() % 101;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

int compare_processes(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;
    return p1->priority - p2->priority;
}

void print_processes(Process processes[], int num_processes) {
    for (int i = 0; i < num_processes; i++) {
        printf("%-10s %4d %6d %6d %6d %6d\n", processes[i].name,
               processes[i].priority, processes[i].start_time,
               processes[i].burst_time, processes[i].waiting_time,
               processes[i].turnaround_time);
    }
}

int main() {
    srand(time(NULL));
    Process processes[MAX_PROCESSES];
    int num_processes = rand() % (MAX_PROCESSES - 1) + 1;
    init_processes(processes, num_processes);
    qsort(processes, num_processes, sizeof(Process), compare_processes);
    print_processes(processes, num_processes);
    return 0;
}