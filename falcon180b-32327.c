//Falcon-180B DATASET v1.0 Category: System boot optimizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 100
#define MAX_COMMAND_LENGTH 1000
#define MAX_CPU_USAGE 100

typedef struct {
    char command[MAX_COMMAND_LENGTH];
    int pid;
    int cpu_usage;
    time_t start_time;
} process;

process processes[MAX_PROCESSES];
int num_processes = 0;

void add_process(char* command) {
    if (num_processes >= MAX_PROCESSES) {
        printf("Error: Maximum number of processes exceeded\n");
        return;
    }
    process* new_process = &processes[num_processes];
    strcpy(new_process->command, command);
    new_process->pid = getpid();
    new_process->cpu_usage = 0;
    new_process->start_time = time(NULL);
    num_processes++;
}

void update_cpu_usage() {
    for (int i = 0; i < num_processes; i++) {
        process* current_process = &processes[i];
        long current_time = time(NULL);
        if (current_time - current_process->start_time > 1) {
            float cpu_percent = (float)current_process->cpu_usage / (current_time - current_process->start_time);
            if (cpu_percent > MAX_CPU_USAGE) {
                current_process->cpu_usage = MAX_CPU_USAGE;
            } else {
                current_process->cpu_usage = (int)cpu_percent;
            }
        }
    }
}

void print_processes() {
    printf("Processes:\n");
    for (int i = 0; i < num_processes; i++) {
        process* current_process = &processes[i];
        printf("%s (%d)\n", current_process->command, current_process->pid);
        printf("\tCPU usage: %d%%\n", current_process->cpu_usage);
    }
}

int main() {
    add_process("boot_optimizer");
    while (1) {
        update_cpu_usage();
        print_processes();
        sleep(1);
    }
    return 0;
}