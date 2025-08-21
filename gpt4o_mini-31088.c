//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define PROCESS_COUNT 5
#define TIME_QUANTUM 3

typedef struct {
    char name[10];
    int burst_time;
    int remaining_time;
} Process;

void create_processes(Process processes[]) {
    char *names[] = {"Echo", "Whisper", "Shadow", "Serpent", "Dreamer"};
    for (int i = 0; i < PROCESS_COUNT; i++) {
        strcpy(processes[i].name, names[i]);
        processes[i].burst_time = rand() % 10 + 1; // Random burst time between 1 to 10
        processes[i].remaining_time = processes[i].burst_time;
    }
}

void display_processes(Process processes[]) {
    printf("In the realm of CPU, a whimsical gathering:\n");
    for (int i = 0; i < PROCESS_COUNT; i++) {
        printf("Process: %s, Burst Time: %d, Remaining Time: %d\n",
               processes[i].name, processes[i].burst_time, processes[i].remaining_time);
    }
    printf("\n");
}

void round_robin(Process processes[]) {
    int all_done;
    int time = 0;

    do {
        all_done = 1; // Assume all processes are done
        for (int i = 0; i < PROCESS_COUNT; i++) {
            if (processes[i].remaining_time > 0) {
                all_done = 0; // There's at least one process still running
                time += (processes[i].remaining_time > TIME_QUANTUM) 
                        ? TIME_QUANTUM 
                        : processes[i].remaining_time;
                
                printf("Time %d: The ethereal %s dances with the hands of time.\n", time, processes[i].name);
                
                processes[i].remaining_time -= TIME_QUANTUM;
                if (processes[i].remaining_time < 0) {
                    processes[i].remaining_time = 0; // Ensure no negative time remains
                }
                
                printf("Time %d: The final whispers of %s fade into oblivion.\n", time, processes[i].name);
            }
        }
    } while (!all_done);
}

int main() {
    srand(time(NULL));
    Process processes[PROCESS_COUNT];

    create_processes(processes);
    display_processes(processes);
    round_robin(processes);

    printf("As the sun sets on the CPU realm, all processes have danced their final dance.\n");
    return 0;
}