//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>

#define MAX_PROCESSES 10  // Maximum number of processes
#define TIME_QUANTUM 2    // Time quantum for CPU scheduling

typedef struct {
    int id;
    int burst_time;
    int remaining_time;
    int wait_time;
} Process;

Process processes[MAX_PROCESSES];
int process_count = 0;
pthread_mutex_t lock;

void *cpu_scheduler(void *arg) {
    int remaining_processes = process_count;
    int current_time = 0;

    while (remaining_processes > 0) {
        for (int i = 0; i < process_count; i++) {
            pthread_mutex_lock(&lock);

            if (processes[i].remaining_time > 0) {
                if (processes[i].remaining_time > TIME_QUANTUM) {
                    current_time += TIME_QUANTUM;
                    processes[i].remaining_time -= TIME_QUANTUM;
                } else {
                    current_time += processes[i].remaining_time;
                    processes[i].wait_time = current_time - processes[i].burst_time;
                    processes[i].remaining_time = 0;
                    remaining_processes--;
                    printf("Process %d finished at time %d with wait time %d\n", 
                            processes[i].id, current_time, processes[i].wait_time);
                }
            }

            pthread_mutex_unlock(&lock);
            sleep(1); // Simulate time passing
        }
    }

    return NULL;
}

void add_process(int burst_time) {
    if (process_count < MAX_PROCESSES) {
        processes[process_count].id = process_count + 1;
        processes[process_count].burst_time = burst_time;
        processes[process_count].remaining_time = burst_time;
        processes[process_count].wait_time = 0;
        process_count++;
    } else {
        printf("Cannot add more processes\n");
    }
}

void print_processes() {
    printf("\nProcess ID  Burst Time  Remaining Time  Wait Time\n");
    for (int i = 0; i < process_count; i++) {
        printf("    %d            %d             %d           %d\n", 
                processes[i].id, processes[i].burst_time, processes[i].remaining_time, processes[i].wait_time);
    }
}

int main() {
    pthread_t scheduler_thread;
    pthread_mutex_init(&lock, NULL);

    add_process(5);
    add_process(3);
    add_process(8);
    add_process(6);
    
    print_processes();

    pthread_create(&scheduler_thread, NULL, cpu_scheduler, NULL);
    pthread_join(scheduler_thread, NULL);
    
    printf("\nFinal States:\n");
    print_processes();

    pthread_mutex_destroy(&lock);
    return 0;
}