//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_SERVICES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int load_time; // load time in milliseconds
    int enabled;   // 1 if enabled, 0 if disabled
} Service;

void initialize_services(Service services[], int count) {
    char *service_names[] = {
        "NetworkManager", "Bluetooth", "Apache", "MySQL", "SSH",
        "Cron", "Syslog", "CUPS", "Avahi", "Firewalld"
    };
    srand(time(NULL));

    for (int i = 0; i < count; i++) {
        strncpy(services[i].name, service_names[i], MAX_NAME_LENGTH);
        services[i].load_time = rand() % 201 + 100; // load time between 100ms and 300ms
        services[i].enabled = 1; // all services start enabled
    }
}

void print_services(const Service services[], int count) {
    printf("\nCurrent Services:\n");
    printf("%-20s %-10s %-10s\n", "Service Name", "Load Time", "Enabled");
    for (int i = 0; i < count; i++) {
        printf("%-20s %-10d %-10s\n", services[i].name, services[i].load_time, 
            services[i].enabled ? "Yes" : "No");
    }
}

int calculate_total_load_time(const Service services[], int count) {
    int total_time = 0;
    for (int i = 0; i < count; i++) {
        if (services[i].enabled) {
            total_time += services[i].load_time;
        }
    }
    return total_time;
}

void optimize_services(Service services[], int count) {
    printf("\nOptimizing services...\n");
    // Disable services that are less critical
    for (int i = 0; i < count; i++) {
        if (strcmp(services[i].name, "Bluetooth") == 0 || strcmp(services[i].name, "Avahi") == 0) {
            services[i].enabled = 0;
            printf("Disabled: %s\n", services[i].name);
        }
    }
    printf("Optimized services successfully.\n");
}

void simulate_boot_time(int total_time) {
    printf("\nSimulating boot time...\n");
    printf("Estimated boot time: %d ms\n", total_time);
    usleep(total_time * 1000); // Convert ms to microseconds
    printf("Boot simulation completed.\n");
}

int main() {
    Service services[MAX_SERVICES];
    initialize_services(services, MAX_SERVICES);
    
    print_services(services, MAX_SERVICES);

    int total_load_time = calculate_total_load_time(services, MAX_SERVICES);
    printf("\nTotal Load Time Before Optimization: %d ms\n", total_load_time);
    
    optimize_services(services, MAX_SERVICES);
    
    total_load_time = calculate_total_load_time(services, MAX_SERVICES);
    printf("Total Load Time After Optimization: %d ms\n", total_load_time);
    
    simulate_boot_time(total_load_time);
    
    return 0;
}