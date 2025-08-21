//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_SERVICES 50
#define MAX_PROCESSES 50

typedef struct {
    char name[50];
    int startup_time; // in milliseconds
    int priority;     // 1 - high, 5 - low
} Service;

typedef struct {
    char name[50];
    int boot_time; // in milliseconds
    int importance; // 1 - high, 5 - low
} Process;

Service services[MAX_SERVICES];
Process processes[MAX_PROCESSES];
int service_count = 0;
int process_count = 0;

void add_service(const char* name, int startup_time, int priority) {
    if (service_count < MAX_SERVICES) {
        strncpy(services[service_count].name, name, sizeof(services[service_count].name));
        services[service_count].startup_time = startup_time;
        services[service_count].priority = priority;
        service_count++;
    }
}

void add_process(const char* name, int boot_time, int importance) {
    if (process_count < MAX_PROCESSES) {
        strncpy(processes[process_count].name, name, sizeof(processes[process_count].name));
        processes[process_count].boot_time = boot_time;
        processes[process_count].importance = importance;
        process_count++;
    }
}

void optimize_boot() {
    printf("Optimizing boot processes...\n");
    for (int i = 0; i < service_count; i++) {
        // Custom logic to prioritize critical services
        if (services[i].priority <= 2) {
            printf("Starting critical service: %s (Startup Time: %d ms)\n", services[i].name, services[i].startup_time);
        } else {
            printf("Deferring non-critical service: %s (Startup Time: %d ms)\n", services[i].name, services[i].startup_time);
        }
    }
    
    for (int i = 0; i < process_count; i++) {
        // Custom logic based on importance for processes
        if (processes[i].importance <= 2) {
            printf("Booting essential process: %s (Boot Time: %d ms)\n", processes[i].name, processes[i].boot_time);
        } else {
            printf("Deferring less important process: %s (Boot Time: %d ms)\n", processes[i].name, processes[i].boot_time);
        }
    }

    printf("Boot optimization completed successfully!\n");
}

void display_services() {
    printf("\nRegistered Services:\n");
    for (int i = 0; i < service_count; i++) {
        printf("Service Name: %s, Startup Time: %d ms, Priority: %d\n", 
                services[i].name, services[i].startup_time, services[i].priority);
    }
}

void display_processes() {
    printf("\nRegistered Processes:\n");
    for (int i = 0; i < process_count; i++) {
        printf("Process Name: %s, Boot Time: %d ms, Importance: %d\n", 
                processes[i].name, processes[i].boot_time, processes[i].importance);
    }
}

int main() {
    // Adding example services
    add_service("Network Service", 300, 1);
    add_service("Database Service", 500, 2);
    add_service("Backup Service", 700, 4);
    add_service("Logging Service", 200, 3);

    // Adding example processes
    add_process("User Interface", 600, 2);
    add_process("Background Sync", 400, 3);
    add_process("File Management", 800, 5);

    // Display services and processes
    display_services();
    display_processes();

    // Optimize boot
    optimize_boot();

    return 0;
}