//MISTRAL-7B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCS 10
#define MAX_EVENTS 10

typedef struct {
    int pid;
    int arrival_time;
    int burst_time;
    int remaining_time;
    int waiting_time;
} Process;

Process process_list[MAX_PROCS];
int num_processes = 0;
int clock = 0;

void add_process(int pid, int arrival_time, int burst_time) {
    if (num_processes >= MAX_PROCS) {
        printf("Queue is full.\n");
        return;
    }
    process_list[num_processes].pid = pid;
    process_list[num_processes].arrival_time = arrival_time;
    process_list[num_processes].burst_time = burst_time;
    process_list[num_processes].remaining_time = burst_time;
    process_list[num_processes].waiting_time = 0;
    num_processes++;
}

void print_process_list() {
    for (int i = 0; i < num_processes; i++) {
        printf("P%d: Arrival Time = %d, Burst Time = %d, Remaining Time = %d, Waiting Time = %d\n",
               process_list[i].pid, process_list[i].arrival_time, process_list[i].burst_time,
               process_list[i].remaining_time, process_list[i].waiting_time);
    }
}

int main() {
    int num_events = 0;
    int event_list[MAX_EVENTS][2];

    add_process(1, 0, 3);
    add_process(2, 1, 5);
    add_process(3, 4, 2);

    event_list[num_events][0] = 0;
    event_list[num_events][1] = 0;
    num_events++;

    while (num_events > 0 || num_processes > 0) {
        if (num_events > 0 && clock == event_list[num_events - 1][0]) {
            num_events--;
            int pid = event_list[num_events][0];
            int event = event_list[num_events][1];
            if (event == 1) { // Arrival event
                add_process(pid, clock, process_list[num_processes - 1].burst_time);
            }
            continue;
        }

        if (num_processes > 0 && process_list[0].remaining_time > 0) {
            if (process_list[0].remaining_time <= clock - process_list[0].arrival_time) {
                process_list[0].remaining_time = 0;
                process_list[0].waiting_time += clock - process_list[0].arrival_time;
                num_processes--;
                clock += process_list[0].burst_time;

                // Add completion event
                event_list[num_events][0] = clock;
                event_list[num_events][1] = 2;
                num_events++;
            } else {
                clock += 1;
                process_list[0].remaining_time--;
            }
        } else {
            clock++;
        }
    }

    print_process_list();

    return 0;
}