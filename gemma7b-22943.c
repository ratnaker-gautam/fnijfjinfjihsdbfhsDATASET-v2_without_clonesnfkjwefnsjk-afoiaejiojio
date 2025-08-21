//Gemma-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_PROCESSES 10
#define MAX_INSTRUCTIONS 100

typedef struct Process {
    int id;
    int instructions[MAX_INSTRUCTIONS];
    int current_instruction;
    int state;
} Process;

Process processes[MAX_PROCESSES];

void schedule() {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        switch (processes[i].state) {
            case 0:
                processes[i].state = 1;
                processes[i].current_instruction = 0;
                break;
            case 1:
                processes[i].current_instruction++;
                if (processes[i].current_instruction >= MAX_INSTRUCTIONS) {
                    processes[i].state = 2;
                }
                break;
            case 2:
                printf("Process %d finished.\n", processes[i].id);
                break;
        }
    }
}

int main() {
    int i;
    for (i = 0; i < MAX_PROCESSES; i++) {
        processes[i].id = i + 1;
        processes[i].state = 0;
    }

    processes[0].instructions[0] = 10;
    processes[0].instructions[1] = 20;
    processes[0].instructions[2] = 30;

    processes[1].instructions[0] = 20;
    processes[1].instructions[1] = 30;
    processes[1].instructions[2] = 40;

    processes[2].instructions[0] = 30;
    processes[2].instructions[1] = 40;
    processes[2].instructions[2] = 50;

    while (1) {
        schedule();
        sleep(1);
    }

    return 0;
}