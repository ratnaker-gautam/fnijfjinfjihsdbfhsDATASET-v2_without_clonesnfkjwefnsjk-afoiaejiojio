//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME 20

typedef struct {
    char name[MAX_PROCESS_NAME];
    int priority;
    int burst_time;
    int waiting_time;
    int turnaround_time;
} Process;

void init_processes(Process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        strcpy(processes[i].name, "");
        processes[i].priority = 0;
        processes[i].burst_time = 0;
        processes[i].waiting_time = 0;
        processes[i].turnaround_time = 0;
    }
}

int compare_priority(const void *a, const void *b) {
    const Process *p1 = a;
    const Process *p2 = b;
    return p1->priority - p2->priority;
}

void print_processes(Process *processes) {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        if (strlen(processes[i].name) > 0) {
            printf("%s (%d)\n", processes[i].name, processes[i].priority);
        }
    }
}

int main() {
    Process processes[MAX_PROCESSES];
    init_processes(processes);

    int num_processes = 0;
    char input[MAX_PROCESS_NAME];
    while (num_processes < MAX_PROCESSES) {
        printf("Enter process name (leave blank to finish): ");
        scanf("%s", input);
        if (strlen(input) > 0) {
            strcpy(processes[num_processes].name, input);
            printf("Enter process priority (0-9): ");
            scanf("%d", &processes[num_processes].priority);
            num_processes++;
        }
    }

    qsort(processes, num_processes, sizeof(Process), compare_priority);

    printf("Processes sorted by priority:\n");
    print_processes(processes);

    return 0;
}