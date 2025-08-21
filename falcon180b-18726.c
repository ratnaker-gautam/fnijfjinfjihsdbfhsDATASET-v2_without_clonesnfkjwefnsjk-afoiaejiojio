//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_PROCESS_NAME_LENGTH 100

typedef struct {
    char name[MAX_PROCESS_NAME_LENGTH];
    int priority;
} process;

int compare_processes(const void *a, const void *b) {
    const process *p1 = a;
    const process *p2 = b;

    if (p1->priority > p2->priority) {
        return 1;
    } else if (p1->priority < p2->priority) {
        return -1;
    } else {
        return 0;
    }
}

void run_processes(process *processes, int num_processes) {
    qsort(processes, num_processes, sizeof(process), compare_processes);

    for (int i = 0; i < num_processes; i++) {
        printf("Running process %s with priority %d\n", processes[i].name, processes[i].priority);
        sleep(1 - processes[i].priority);
    }
}

int main() {
    srand(time(NULL));

    process processes[MAX_PROCESSES];
    int num_processes = 0;

    while (num_processes < MAX_PROCESSES) {
        char name[MAX_PROCESS_NAME_LENGTH];
        int priority = rand() % 10;

        sprintf(name, "Process %d", num_processes + 1);

        if (num_processes == 0 || processes[num_processes - 1].priority <= priority) {
            strcpy(processes[num_processes].name, name);
            processes[num_processes].priority = priority;
            num_processes++;
        }
    }

    run_processes(processes, num_processes);

    return 0;
}