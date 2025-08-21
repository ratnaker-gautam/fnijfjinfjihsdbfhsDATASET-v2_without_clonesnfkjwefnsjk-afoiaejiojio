//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 20

typedef struct {
    char name[50];
    int enabled;
} Service;

Service services[MAX_SERVICES];
int service_count = 0;

void init_services() {
    // Initializing some mock services for demonstration.
    strcpy(services[0].name, "SSH Daemon");
    services[0].enabled = 1;

    strcpy(services[1].name, "Web Server");
    services[1].enabled = 1;

    strcpy(services[2].name, "Database");
    services[2].enabled = 0;

    strcpy(services[3].name, "File Sync");
    services[3].enabled = 0;

    service_count = 4; // Total services initialized
}

void display_services() {
    printf("Available Services:\n");
    for (int i = 0; i < service_count; i++) {
        printf("%d. %s [%s]\n", i + 1, services[i].name, services[i].enabled ? "Enabled" : "Disabled");
    }
}

void toggle_service(int index) {
    if (index < 0 || index >= service_count) {
        printf("Invalid service index!\n");
        return;
    }
    
    services[index].enabled = !services[index].enabled;
    printf("%s has been %s.\n", services[index].name, services[index].enabled ? "enabled" : "disabled");
}

void optimize_boot() {
    printf("Optimizing boot by disabling unwanted services...\n");
    
    // Simple logic to disable all services that are not needed
    for (int i = 0; i < service_count; i++) {
        if (strcmp(services[i].name, "Web Server") == 0) {
            services[i].enabled = 0; // Disable web server for optimization
            printf("%s has been disabled for boot optimization.\n", services[i].name);
        }
    }
}

void save_optimized_settings() {
    // Simulation of saving settings to a persistent storage
    printf("Saving current service settings...\n");
    for (int i = 0; i < service_count; i++) {
        printf("Service: %s | Status: %s\n", services[i].name, services[i].enabled ? "Enabled" : "Disabled");
    }
    printf("Settings saved successfully!\n");
}

int main() {
    int choice;
    
    init_services();

    while (1) {
        printf("\n=== Boot Optimizer Menu ===\n");
        display_services();
        
        printf("\nOptions:\n");
        printf("1. Toggle Service\n");
        printf("2. Optimize Boot\n");
        printf("3. Save Settings\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        if (choice == 4) {
            printf("Exiting Boot Optimizer.\n");
            break;
        }

        switch (choice) {
            case 1: {
                int service_index;
                printf("Enter service number to toggle (1-%d): ", service_count);
                scanf("%d", &service_index);
                toggle_service(service_index - 1);
                break;
            }
            case 2:
                optimize_boot();
                break;
            case 3:
                save_optimized_settings();
                break;
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}