//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_SERVICES 10
#define SERVICE_NAME_LENGTH 50

typedef struct {
    char name[SERVICE_NAME_LENGTH];
    int boot_time;
    int is_enabled; // 1 for enabled, 0 for disabled
} Service;

Service services[MAX_SERVICES];
int service_count = 0;

void add_service(const char* name, int boot_time, int enabled) {
    if (service_count < MAX_SERVICES) {
        strncpy(services[service_count].name, name, SERVICE_NAME_LENGTH);
        services[service_count].boot_time = boot_time;
        services[service_count].is_enabled = enabled;
        service_count++;
    } else {
        printf("Max services limit reached.\n");
    }
}

void print_service_report() {
    printf("\n--- Service Boot Time Report ---\n");
    for (int i = 0; i < service_count; i++) {
        printf("Service: %s | Boot Time: %d seconds | Status: %s\n",
               services[i].name,
               services[i].boot_time,
               services[i].is_enabled ? "Enabled" : "Disabled");
    }
}

int calculate_total_boot_time() {
    int total_time = 0;
    for (int i = 0; i < service_count; i++) {
        if (services[i].is_enabled) {
            total_time += services[i].boot_time;
        }
    }
    return total_time;
}

void optimize_services() {
    for (int i = 0; i < service_count; i++) {
        if (services[i].boot_time > 5 && services[i].is_enabled) {
            printf("Suggestion: Disable service %s to improve boot time.\n", services[i].name);
        }
    }
}

void toggle_service(const char* service_name) {
    for (int i = 0; i < service_count; i++) {
        if (strcmp(services[i].name, service_name) == 0) {
            services[i].is_enabled = !services[i].is_enabled;
            printf("Service %s has been %s.\n", services[i].name, 
                   services[i].is_enabled ? "enabled" : "disabled");
            return;
        }
    }
    printf("Service %s not found.\n", service_name);
}

int main() {
    // Add some mock services
    add_service("NetworkManager", 3, 1);
    add_service("Bluetooth", 6, 1);
    add_service("Multimedia", 8, 1);
    add_service("Printer", 4, 1);
    add_service("Firewall", 2, 1);
    
    // Print the report of services
    print_service_report();

    // Calculate and print total boot time
    int total_boot_time = calculate_total_boot_time();
    printf("\nTotal system boot time: %d seconds\n", total_boot_time);

    // Provide optimization suggestions
    optimize_services();

    // Example: Toggle a service
    toggle_service("Bluetooth");

    // Print the updated service report
    print_service_report();

    // Recalculate and print new total boot time
    total_boot_time = calculate_total_boot_time();
    printf("\nNew total system boot time: %d seconds\n", total_boot_time);

    return 0;
}