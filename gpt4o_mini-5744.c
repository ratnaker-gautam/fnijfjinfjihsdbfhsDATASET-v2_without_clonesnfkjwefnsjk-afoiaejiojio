//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 10

typedef struct {
    char name[50];
    int enabled;
    int load_time; // in milliseconds
} Service;

Service services[MAX_SERVICES];
int service_count = 0;

void add_service(const char *name, int load_time) {
    if (service_count < MAX_SERVICES) {
        strcpy(services[service_count].name, name);
        services[service_count].enabled = 1; // enabled by default
        services[service_count].load_time = load_time;
        service_count++;
    } else {
        printf("Cannot add more services. Maximum limit reached.\n");
    }
}

void toggle_service(const char *name) {
    for (int i = 0; i < service_count; i++) {
        if (strcmp(services[i].name, name) == 0) {
            services[i].enabled = !services[i].enabled;
            printf("Service %s is now %s.\n", services[i].name, services[i].enabled ? "enabled" : "disabled");
            return;
        }
    }
    printf("Service %s not found.\n", name);
}

void optimize_boot() {
    int total_load_time = 0;
    printf("Optimizing boot...\n");
    printf("Enabled services:\n");
    for (int i = 0; i < service_count; i++) {
        if (services[i].enabled) {
            printf("- %s (Load time: %d ms)\n", services[i].name, services[i].load_time);
            total_load_time += services[i].load_time;
        }
    }
    printf("Total boot time: %d ms\n", total_load_time);
}

void show_status() {
    printf("\nBoot Service Status:\n");
    for (int i = 0; i < service_count; i++) {
        printf("Service: %s, Status: %s, Load Time: %d ms\n", 
                services[i].name, 
                services[i].enabled ? "Enabled" : "Disabled", 
                services[i].load_time);
    }
}

void display_menu() {
    printf("\nBoot Optimizer Menu:\n");
    printf("1. Add Service\n");
    printf("2. Toggle Service\n");
    printf("3. Optimize Boot\n");
    printf("4. Show Status\n");
    printf("5. Exit\n");
}

int main() {
    int choice, load_time;
    char service_name[50];

    // Adding default services
    add_service("Network", 200);
    add_service("Logging", 100);
    add_service("Database", 300);
    add_service("Security", 150);
    add_service("Diagnostics", 250);

    while (1) {
        display_menu();
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter service name: ");
                scanf("%s", service_name);
                printf("Enter load time (ms): ");
                scanf("%d", &load_time);
                add_service(service_name, load_time);
                break;
            case 2:
                printf("Enter service name to toggle: ");
                scanf("%s", service_name);
                toggle_service(service_name);
                break;
            case 3:
                optimize_boot();
                break;
            case 4:
                show_status();
                break;
            case 5:
                printf("Exiting program...\n");
                exit(0);
            default:
                printf("Invalid option. Please try again.\n");
        }
    }
    return 0;
}