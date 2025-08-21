//GPT-4o-mini DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <pthread.h>
#include <time.h>
#include <signal.h>

#define MAX_PROCESSES 10
#define TIME_SLICE 100000 // Time slice in microseconds for Round Robin
#define NAME_LEN 20

typedef struct {
    char name[NAME_LEN];
    int burst_time;
    int remaining_time;
} Process;

Process processes[MAX_PROCESSES];
int num_processes = 0;
int current_process_index = 0;
pthread_mutex_t lock;

// Function to simulate time spent by a process
void sleep_process(int time) {
    usleep(time);
}

// Function to add a process
void add_process(char* name, int burst_time) {
    if (num_processes < MAX_PROCESSES) {
        strncpy(processes[num_processes].name, name, NAME_LEN);
        processes[num_processes].burst_time = burst_time;
        processes[num_processes].remaining_time = burst_time;
        num_processes++;
    } else {
        printf("Max number of processes reached!\n");
    }
}

// Function to print process statistics
void print_process_stats() {
    printf("\n--- Process Statistics ---\n");
    for (int i = 0; i < num_processes; i++) {
        printf("Process: %s | Burst Time: %d | Remaining Time: %d\n", 
            processes[i].name, processes[i].burst_time, processes[i].remaining_time);
    }
    printf("-------------------------\n");
}

// Function for Round Robin scheduling
void* round_robin_scheduler(void* arg) {
    while (1) {
        pthread_mutex_lock(&lock);
        
        if (processes[current_process_index].remaining_time > 0) {
            printf("Cybernetically enhancing CPU time for: %s\n", processes[current_process_index].name);
            int time_to_run = (processes[current_process_index].remaining_time > TIME_SLICE) ? TIME_SLICE : processes[current_process_index].remaining_time;
            sleep_process(time_to_run);
            processes[current_process_index].remaining_time -= time_to_run;
            printf("Cybernetic boost consumed by %s, Remaining Time: %d\n", processes[current_process_index].name, processes[current_process_index].remaining_time);
        }

        if (processes[current_process_index].remaining_time <= 0) {
            printf("Process %s completed its tasks in the neon-lit atmosphere of the cyber city!\n", processes[current_process_index].name);
        }

        current_process_index = (current_process_index + 1) % num_processes; // Rotate to the next process
        pthread_mutex_unlock(&lock);
        
        usleep(10000); // Short sleep to prevent busy-waiting
    }
    return NULL;
}

// Signal handler to gracefully exit
void signal_handler(int signum) {
    printf("\nScheduler terminating...\n");
    exit(0);
}

int main() {
    signal(SIGINT, signal_handler);
    pthread_mutex_init(&lock, NULL);
    
    // Populating processes (inspired by cyberpunk names)
    add_process("NeonBlade", 500000);
    add_process("DataGhost", 300000);
    add_process("CyberShogun", 400000);
    add_process("PixelHacker", 250000);
    add_process("Synthwave", 450000);

    pthread_t scheduler_thread;
    pthread_create(&scheduler_thread, NULL, round_robin_scheduler, NULL);

    while (1) {
        print_process_stats();
        usleep(200000); // Print every 200ms for a synaptic refresh
    }

    pthread_join(scheduler_thread, NULL);
    pthread_mutex_destroy(&lock);
    return 0;
}