//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 10
#define CONFIG_FILE "boot_config.txt"

// A structure to hold service information
struct BootService {
    char name[50];
    int priority;
    int enabled;
};

// Function prototypes
void load_configuration(struct BootService services[], int *service_count);
void optimize_services(struct BootService services[], int service_count);
void display_services(const struct BootService services[], int service_count);

int main() {
    struct BootService services[MAX_SERVICES];
    int service_count = 0;

    // Load configuration from file
    load_configuration(services, &service_count);

    // Display loaded services before optimization
    printf("Services before optimization:\n");
    display_services(services, service_count);

    // Optimize services for boot
    optimize_services(services, service_count);

    // Display the optimized services
    printf("\nServices after optimization:\n");
    display_services(services, service_count);

    return 0;
}

// Function to load the boot services configuration from a file
void load_configuration(struct BootService services[], int *service_count) {
    FILE *file = fopen(CONFIG_FILE, "r");
    if (file == NULL) {
        perror("Could not open configuration file");
        exit(EXIT_FAILURE);
    }

    while (*service_count < MAX_SERVICES && 
           fscanf(file, "%49s %d %d", services[*service_count].name, 
           &services[*service_count].priority, &services[*service_count].enabled) == 3) {
        (*service_count)++;
    }

    fclose(file);
}

// Function to optimize boot services based on priority and enabled status
void optimize_services(struct BootService services[], int service_count) {
    for (int i = 0; i < service_count; i++) {
        if (services[i].enabled == 0) {
            printf("Disabling service: %s\n", services[i].name);
        } else {
            // Simple optimization based on priority (higher number = higher priority)
            if (services[i].priority < 5) {  // Arbitrarily chosen low priority
                printf("Lowering priority of service: %s\n", services[i].name);
                services[i].priority += 5; // Increase priority
            }
        }
    }
}

// Function to display the boot services
void display_services(const struct BootService services[], int service_count) {
    printf("Service Name\tPriority\tEnabled\n");
    printf("------------\t--------\t-------\n");
    for (int i = 0; i < service_count; i++) {
        printf("%s\t\t%d\t\t%s\n", services[i].name, services[i].priority, 
               services[i].enabled ? "Yes" : "No");
    }
}