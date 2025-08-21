//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

void swap(int *a, int *b) {
    int temp = *a;
    *a = *b;
    *b = temp;
}

void schedule_process(int *processes, int num_processes) {
    int i;
    int j;
    int swapped;

    for (i = 0; i < num_processes; i++) {
        printf("Process %d\n", i + 1);
    }

    for (i = 0; i < num_processes - 1; i++) {
        for (j = i + 1; j < num_processes; j++) {
            swapped = 0;
            for (int k = 0; k < num_processes; k++) {
                if (processes[k] > processes[k + 1]) {
                    swapped = 1;
                    break;
                }
            }
            if (swapped == 1) {
                swap(&processes[i], &processes[j]);
            }
        }
    }

    for (i = 0; i < num_processes; i++) {
        printf("Process %d\n", i + 1);
    }
}

int main() {
    srand(time(0));
    int num_processes = 10;
    int processes[num_processes];

    for (int i = 0; i < num_processes; i++) {
        processes[i] = rand() % 100;
    }

    schedule_process(processes, num_processes);

    return 0;
}