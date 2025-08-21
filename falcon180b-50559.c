//Falcon-180B DATASET v1.0 Category: CPU Scheduling Algorithms ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <sched.h>

#define MAX_PROCESSES 10
#define MAX_PROCESS_NAME 20
#define MAX_PROCESS_PRIORITY 10
#define MAX_PROCESS_BURST_TIME 100

typedef struct {
    int process_id;
    char process_name[MAX_PROCESS_NAME];
    int process_priority;
    int process_burst_time;
    int process_remaining_burst_time;
} process_t;

process_t process_list[MAX_PROCESSES];
int current_process = 0;
int quantum = 2;
int time_slice = 0;
int total_processes = 0;

void add_process(int process_id, char process_name[MAX_PROCESS_NAME], int process_priority, int process_burst_time) {
    process_t temp_process;
    temp_process.process_id = process_id;
    strcpy(temp_process.process_name, process_name);
    temp_process.process_priority = process_priority;
    temp_process.process_burst_time = process_burst_time;
    temp_process.process_remaining_burst_time = process_burst_time;
    process_list[total_processes] = temp_process;
    total_processes++;
}

void execute_processes() {
    while(total_processes > 0) {
        if(process_list[current_process].process_remaining_burst_time > 0) {
            if(process_list[current_process].process_remaining_burst_time >= quantum) {
                process_list[current_process].process_remaining_burst_time -= quantum;
                time_slice += quantum;
            } else {
                process_list[current_process].process_remaining_burst_time = 0;
                time_slice += process_list[current_process].process_remaining_burst_time;
            }
        } else {
            current_process = (current_process + 1) % total_processes;
        }
    }
}

int main() {
    int i;
    for(i = 0; i < MAX_PROCESSES; i++) {
        add_process(i+1, "Process ", i+1, 10);
    }
    srand(time(NULL));
    for(i = 0; i < MAX_PROCESSES; i++) {
        process_list[i].process_remaining_burst_time = rand() % MAX_PROCESS_BURST_TIME;
    }
    execute_processes();
    return 0;
}