//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/sysinfo.h>

#define MAX_SERVICES 50
#define NAME_LENGTH 30

typedef struct Service {
    char name[NAME_LENGTH];
    int priority;
    int start_time; // in seconds
} Service;

Service services[MAX_SERVICES];
int service_count = 0;

void add_service(const char* name, int priority, int start_time) {
    if (service_count < MAX_SERVICES) {
        strncpy(services[service_count].name, name, NAME_LENGTH);
        services[service_count].priority = priority;
        services[service_count].start_time = start_time;
        service_count++;
    } else {
        printf("Maximum number of services reached.\n");
    }
}

int compare_services(const void* a, const void* b) {
    return ((Service*)b)->priority - ((Service*)a)->priority; // Higher priority first
}

void optimize_boot_sequence() {
    qsort(services, service_count, sizeof(Service), compare_services);

    int total_time = 0;

    printf("\nOptimized Boot Sequence:\n");
    for (int i = 0; i < service_count; i++) {
        total_time += services[i].start_time;
        printf("Service: %s | Priority: %d | Start Time: %ds\n", 
                services[i].name, services[i].priority, total_time);
        sleep(services[i].start_time); // Simulating service startup time
    }

    printf("\nTotal Boot Time: %ds\n", total_time);
}

void print_services() {
    printf("\nRegistered Services (%d):\n", service_count);
    for (int i = 0; i < service_count; i++) {
        printf("Service: %s | Priority: %d | Start Time: %ds\n", 
                services[i].name, services[i].priority, services[i].start_time);
    }
}

void simulate_user_input() {
    add_service("Network Service", 9, 2);
    add_service("File System", 7, 3);
    add_service("Logging Service", 5, 1);
    add_service("Database Connection", 8, 4);
    add_service("Web Server", 6, 2);
    add_service("Background Task", 3, 1);
}

int main() {
    printf("Boot Optimizer Program\n");
    printf(" =======================\n");

    simulate_user_input();
    print_services();
    
    optimize_boot_sequence();
    
    return 0;
}