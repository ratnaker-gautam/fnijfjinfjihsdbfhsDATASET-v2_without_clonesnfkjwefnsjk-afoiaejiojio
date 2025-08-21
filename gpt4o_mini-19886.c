//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_PROCESSES 10
#define NAME_LENGTH 32

typedef struct {
    char name[NAME_LENGTH];
    int priority;
    int load_time; // Assume this is in milliseconds
} Process;

typedef struct {
    Process processes[MAX_PROCESSES];
    int count;
} ProcessList;

// Function to initialize the process list
void init_process_list(ProcessList *list) {
    list->count = 0;
}

// Function to add a process
void add_process(ProcessList *list, const char *name, int priority, int load_time) {
    if (list->count < MAX_PROCESSES) {
        strncpy(list->processes[list->count].name, name, NAME_LENGTH);
        list->processes[list->count].priority = priority;
        list->processes[list->count].load_time = load_time;
        list->count++;
    } else {
        printf("Error: Maximum process limit reached!\n");
    }
}

// Function to sort processes by priority (high priority first)
void sort_processes(ProcessList *list) {
    for (int i = 1; i < list->count; i++) {
        Process key = list->processes[i];
        int j = i - 1;
        while (j >= 0 && list->processes[j].priority < key.priority) {
            list->processes[j + 1] = list->processes[j];
            j--;
        }
        list->processes[j + 1] = key;
    }
}

// Function to simulate loading of processes
void load_processes(ProcessList *list) {
    printf("Starting process loading sequence...\n");
    for (int i = 0; i < list->count; i++) {
        printf("Loading process: %s with priority %d...\n", list->processes[i].name, list->processes[i].priority);
        usleep(list->processes[i].load_time * 1000); // Convert to microseconds
        printf("Loaded process: %s\n", list->processes[i].name);
    }
    printf("All processes loaded successfully!\n");
}

// Function to display all processes
void display_processes(ProcessList *list) {
    printf("\nProcess List:\n");
    for (int i = 0; i < list->count; i++) {
        printf("Process Name: %s, Priority: %d, Load Time: %d ms\n",
               list->processes[i].name, list->processes[i].priority, list->processes[i].load_time);
    }
}

int main() {
    ProcessList processList;
    init_process_list(&processList);

    // Adding processes with varying priorities and load times
    add_process(&processList, "System Monitor", 5, 200);
    add_process(&processList, "User Interface", 3, 150);
    add_process(&processList, "Network Service", 4, 300);
    add_process(&processList, "Database Service", 2, 250);
    add_process(&processList, "Logging Service", 1, 100);
    add_process(&processList, "Security Service", 5, 400);
    
    // Sort processes based on priority
    sort_processes(&processList);

    // Display sorted processes
    display_processes(&processList);

    // Load processes with simulated time
    load_processes(&processList);

    return 0;
}