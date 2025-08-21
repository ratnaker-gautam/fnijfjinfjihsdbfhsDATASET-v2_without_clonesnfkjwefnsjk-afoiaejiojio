//Falcon2-11B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: recursive
#include <stdio.h>

#define MAX_PROCESSES 10

// Processes are represented by a struct containing their priority and time slice
typedef struct {
    int priority;
    int time_slice;
} Process;

// Process list is represented by an array of size MAX_PROCESSES
Process processes[MAX_PROCESSES];

void schedule() {
    // First process in the queue has highest priority
    int current_priority = 0;
    int current_process = 0;

    // Loop through the process list until all processes have been scheduled
    while (current_priority < 100 && current_process < MAX_PROCESSES) {
        // Check if the current process's time slice has expired
        if (processes[current_process].time_slice <= 0) {
            // If so, reschedule the process
            processes[current_process].time_slice = 1000; // 1000 is a very large number, so it will be rescheduled immediately

            // Get the next process in the queue
            current_process++;

            // If the end of the process list is reached, wrap around to the beginning
            if (current_process == MAX_PROCESSES) {
                current_process = 0;
            }
        } else {
            // If not, decrement the process's time slice
            processes[current_process].time_slice--;

            // Check if the process is done executing
            if (processes[current_process].time_slice <= 0) {
                // If so, get the next process in the queue
                current_process++;

                // If the end of the process list is reached, wrap around to the beginning
                if (current_process == MAX_PROCESSES) {
                    current_process = 0;
                }
            }
        }

        // Check if the current process has the highest priority
        if (processes[current_process].priority > current_priority) {
            // If so, update the current priority and process
            current_priority = processes[current_process].priority;
            current_process = current_process;
        }
    }
}

int main() {
    int process_count = 5; // Number of processes to create

    for (int i = 0; i < process_count; i++) {
        // Create a process with a random priority and time slice
        processes[i].priority = rand() % 100;
        processes[i].time_slice = rand() % 1000;
    }

    // Schedule the processes
    schedule();

    // Print the scheduled processes
    for (int i = 0; i < process_count; i++) {
        printf("Process %d: Priority %d, Time slice %d\n", i + 1, processes[i].priority, processes[i].time_slice);
    }

    return 0;
}