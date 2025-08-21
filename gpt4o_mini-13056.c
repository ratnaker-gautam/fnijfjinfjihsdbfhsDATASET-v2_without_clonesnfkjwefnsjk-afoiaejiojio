//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PROCESSES 10

typedef struct {
    char name[50];
    int ram_required; // RAM required by the process
    int cpu_time;     // CPU time required (in milliseconds)
    int disk_speed;   // Disk speed required (in MB/s)
} Process;

typedef struct {
    int total_ram;
    int cpu_speed; // CPU speed (in MHz)
    int disk_speed; // Disk speed (in MB/s)
} SystemConfig;

void print_processes(Process processes[], int count) {
    printf("Processes:\n");
    for (int i = 0; i < count; i++) {
        printf("Name: %s, RAM: %d MB, CPU time: %d ms, Disk speed: %d MB/s\n", 
               processes[i].name, processes[i].ram_required, 
               processes[i].cpu_time, processes[i].disk_speed);
    }
}

void sort_processes(Process processes[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (processes[i].cpu_time > processes[j].cpu_time) {
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

void optimize_boot_sequence(Process processes[], int count, SystemConfig config) {
    int total_ram = 0;
    printf("\nOptimizing boot sequence based on system configuration...\n");
    printf("System RAM: %d MB, CPU Speed: %d MHz, Disk Speed: %d MB/s\n", 
           config.total_ram, config.cpu_speed, config.disk_speed);

    sort_processes(processes, count);
    
    for (int i = 0; i < count; i++) {
        if (total_ram + processes[i].ram_required <= config.total_ram &&
            processes[i].disk_speed <= config.disk_speed) {

            printf("Loading: %s (RAM: %d, CPU time: %d, Disk speed: %d)\n", 
                   processes[i].name, processes[i].ram_required, 
                   processes[i].cpu_time, processes[i].disk_speed);
            total_ram += processes[i].ram_required;
        } else {
            printf("Skipping: %s (Insufficient resources)\n", processes[i].name);
        }
    }
    
    printf("Total RAM utilized: %d MB\n", total_ram);
}

int main() {
    SystemConfig config = {4096, 3200, 200}; // 4GB RAM, 3200MHz CPU, 200MB/s Disk speed
    Process processes[MAX_PROCESSES] = {
        {"Process A", 512, 150, 100},
        {"Process B", 1024, 300, 150},
        {"Process C", 256, 120, 50},
        {"Process D", 1024, 500, 200},
        {"Process E", 512, 200, 80},
        {"Process F", 128, 100, 20},
        {"Process G", 2048, 1000, 300},
        {"Process H", 256, 80, 30},
        {"Process I", 1024, 400, 150},
        {"Process J", 512, 220, 60}
    };

    int process_count = 10;

    print_processes(processes, process_count);
    optimize_boot_sequence(processes, process_count, config);

    return 0;
}