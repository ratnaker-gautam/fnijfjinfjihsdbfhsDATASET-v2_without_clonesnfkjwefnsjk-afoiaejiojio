//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SERVICES 10
#define SERVICE_NAME_LENGTH 50

typedef struct {
    char name[SERVICE_NAME_LENGTH];
    int priority; // Priority level (lower number = higher priority)
    int is_enabled; // Status of the service (enabled or disabled)
} Service;

Service services[MAX_SERVICES];
int service_count = 0;

void add_service(const char *name, int priority) {
    if (service_count < MAX_SERVICES) {
        strncpy(services[service_count].name, name, SERVICE_NAME_LENGTH);
        services[service_count].priority = priority;
        services[service_count].is_enabled = 1; // Enabled by default
        service_count++;
    } else {
        printf("Service limit reached. Unable to add service: %s\n", name);
    }
}

void disable_service(const char *name) {
    for (int i = 0; i < service_count; i++) {
        if (strcmp(services[i].name, name) == 0) {
            services[i].is_enabled = 0;
            printf("Service %s disabled.\n", name);
            return;
        }
    }
    printf("Service %s not found.\n", name);
}

void print_services() {
    printf("\nRegistered Services and Status:\n");
    for (int i = 0; i < service_count; i++) {
        printf("Service: %s, Priority: %d, Status: %s\n",
               services[i].name, services[i].priority,
               services[i].is_enabled ? "Enabled" : "Disabled");
    }
}

void boot_system() {
    printf("\nBooting System...\n");
    for (int priority = 0; priority < 10; priority++) {
        for (int i = 0; i < service_count; i++) {
            if (services[i].priority == priority && services[i].is_enabled) {
                printf("Starting service: %s...\n", services[i].name);
                sleep(1); // Simulate service starting time
                printf("Service %s started successfully.\n", services[i].name);
            }
        }
    }
    printf("All enabled services have been started!\n");
}

int main() {
    add_service("Network Manager", 1);
    add_service("Database Service", 2);
    add_service("Web Server", 3);
    add_service("Logging Service", 1);
    add_service("Monitoring Service", 2);

    print_services();

    disable_service("Web Server");
    disable_service("Email Service"); // Example of a service that doesn't exist

    print_services();

    boot_system();

    return 0;
}