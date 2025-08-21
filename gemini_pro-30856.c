//GEMINI-pro DATASET v1.0 Category: Task Scheduler ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/time.h>

// Task structure
typedef struct task {
    char *name;
    int priority;
    int arrival_time;
    int execution_time;
    int remaining_time;
} task;

// Process structure to mimic processes
typedef struct process {
    // Task information
    task *task;
    // The time the task should be stopped executing
    int finish_time;
    // The time the task finished executing
    int end_time;
    // Process statistics
    // Default to 0 to match average waiting time calculation
    int last_run_time;
    int waiting_time;
} process;

// Global Variables
// Time unit (in milliseconds)
int time_unit = 100;
// The current time
int current_time = 0;
// Queue to store processes ready to execute
process *ready_queue[100];
// Queue to store processes that have finished executing
process *finished_queue[100];
// Queue to store processes that are waiting to execute
process *waiting_queue[100];
// The number of processes in the ready queue
int ready_queue_size = 0;
// The number of processes in the finished queue
int finished_queue_size = 0;
// The number of processes in the waiting queue
int waiting_queue_size = 0;
// The total number of processes
int total_processes = 0;

// Function to add a process to the ready queue
void add_to_ready_queue(process *p) {
    ready_queue[ready_queue_size++] = p;
}

// Function to add a process to the finished queue
void add_to_finished_queue(process *p) {
    finished_queue[finished_queue_size++] = p;
}

// Function to add a process to the waiting queue
void add_to_waiting_queue(process *p) {
    waiting_queue[waiting_queue_size++] = p;
}

// Function to get the next process from the ready queue
process *get_next_process() {
    // Find the process with the highest priority
    process *next_process = NULL;
    for (int i = 0; i < ready_queue_size; i++) {
        if (!next_process || ready_queue[i]->task->priority > next_process->task->priority) {
            next_process = ready_queue[i];
        }
    }

    // If the process exists
    if (next_process) {
        // Remove it from the ready queue
        int index = -1;
        for (int i = 0; i < ready_queue_size; i++) {
            if (ready_queue[i] == next_process) {
                index = i;
                break;
            }
        }
        if (index != -1) {
            for (int i = index; i < ready_queue_size - 1; i++) {
                ready_queue[i] = ready_queue[i + 1];
            }
            ready_queue_size--;
        }
    }

    return next_process;
}

// Function to simulate the execution of a process
void execute_process(process *p) {
    // Decrement the remaining time of the process
    p->task->remaining_time -= 1;

    // If the process has finished executing
    if (p->task->remaining_time == 0) {
        // Add it to the finished queue
        add_to_finished_queue(p);
    } else {
        // Add it to the ready queue
        add_to_ready_queue(p);
    }
}

// Function to simulate the scheduler
void schedule() {
    // While there are still processes to execute
    while (ready_queue_size > 0 || waiting_queue_size > 0) {
        // Get the next process from the ready queue
        process *next_process = get_next_process();

        // If there is a next process
        if (next_process) {
            // Execute the process
            execute_process(next_process);
            // The time to finish executing the process is the current time plus the execution time of the process
            next_process->finish_time = current_time + next_process->task->execution_time;
            // Update the current time
            current_time = next_process->finish_time;
        } else {
            // If there are no ready processes, wait for the next process to arrive
            int next_arrival_time = -1;
            for (int i = 0; i < waiting_queue_size; i++) {
                if (waiting_queue[i]->task->arrival_time < next_arrival_time || next_arrival_time == -1) {
                    next_arrival_time = waiting_queue[i]->task->arrival_time;
                }
            }
            current_time = next_arrival_time;

            // Add the processes that have arrived to the ready queue
            for (int i = 0; i < waiting_queue_size; i++) {
                if (waiting_queue[i]->task->arrival_time <= current_time) {
                    add_to_ready_queue(waiting_queue[i]);
                    waiting_queue_size--;
                    i--;
                }
            }
        }
    }
}

// Function to print the statistics
void print_statistics() {
    // Calculate the average waiting time
    int total_waiting_time = 0;
    for (int i = 0; i < finished_queue_size; i++) {
        total_waiting_time += finished_queue[i]->waiting_time;
    }
    float avg_waiting_time = (float)total_waiting_time / finished_queue_size;

    // Print the statistics
    printf("Statistics:\n");
    printf("Total number of processes: %d\n", total_processes);
    printf("Average waiting time: %.2f ms\n", avg_waiting_time);
}

int main() {
    // Create 10 tasks
    task tasks[10] = {
        {"Task 1", 1, 0, 5, 5},
        {"Task 2", 2, 2, 3, 3},
        {"Task 3", 3, 4, 4, 4},
        {"Task 4", 4, 6, 2, 2},
        {"Task 5", 5, 8, 1, 1},
        {"Task 6", 6, 10, 3, 3},
        {"Task 7", 7, 12, 2, 2},
        {"Task 8", 8, 14, 1, 1},
        {"Task 9", 9, 16, 5, 5},
        {"Task 10", 10, 18, 2, 2},
    };

    // Create processes for each task
    process processes[10];
    for (int i = 0; i < 10; i++) {
        processes[i].task = &tasks[i];
        processes[i].finish_time = 0;
        processes[i].end_time = 0;
        // Default assuming OS overhead
        processes[i].last_run_time = 1;
        processes[i].waiting_time = 0;
    }

    // Add the processes to the waiting queue
    for (int i = 0; i < 10; i++) {
        add_to_waiting_queue(&processes[i]);
    }

    // Schedule the processes
    schedule();

    // Print the statistics
    print_statistics();

    return 0;
}