//GPT-4o-mini DATASET v1.0 Category: RAM usage monitor ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>

#define MAX_PROCESSES 100
#define MAX_NAME_LENGTH 256

typedef struct {
    int pid; // Process ID
    char name[MAX_NAME_LENGTH]; // Process Name
    float ram_usage; // RAM Usage in MB
} Process;

void monitor_memory_usage(Process processes[], int *count);
void display_memory_usage(Process processes[], int count);
void sort_processes_by_ram(Process processes[], int count);
int get_total_memory_usage(Process processes[], int count);

int main() {
    Process processes[MAX_PROCESSES];
    int count = 0;

    while (1) {
        monitor_memory_usage(processes, &count);
        display_memory_usage(processes, count);
        printf("Total RAM Usage: %d MB\n\n", get_total_memory_usage(processes, count));
        sleep(5); // Pause for 5 seconds before refreshing
    }
    return 0;
}

void monitor_memory_usage(Process processes[], int *count) {
    // Simulated function to retrieve memory usage for each process
    // In a real implementation, you'd use system-specific calls or external libraries

    *count = 0; // Reset count at each refresh
    for (int i = 0; i < MAX_PROCESSES; i++) {
        processes[i].pid = i;
        snprintf(processes[i].name, MAX_NAME_LENGTH, "Process_%d", i);
        processes[i].ram_usage = (rand() % 100) + 1; // Random RAM usage between 1 and 100 MB
        (*count)++;
    }
    sort_processes_by_ram(processes, *count);
}

void display_memory_usage(Process processes[], int count) {
    printf("Process ID\tProcess Name\tRAM Usage (MB)\n");
    printf("-----------------------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t\t%s\t%.2f\n", processes[i].pid, processes[i].name, processes[i].ram_usage);
    }
}

void sort_processes_by_ram(Process processes[], int count) {
    for (int i = 0; i < count - 1; i++) {
        for (int j = i + 1; j < count; j++) {
            if (processes[i].ram_usage < processes[j].ram_usage) {
                // Swap
                Process temp = processes[i];
                processes[i] = processes[j];
                processes[j] = temp;
            }
        }
    }
}

int get_total_memory_usage(Process processes[], int count) {
    int total = 0;
    for (int i = 0; i < count; i++) {
        total += (int)processes[i].ram_usage;
    }
    return total;
}