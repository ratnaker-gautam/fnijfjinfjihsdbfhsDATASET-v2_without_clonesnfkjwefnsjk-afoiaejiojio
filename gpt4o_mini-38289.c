//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 10
#define SERVICE_NAME_LENGTH 30

typedef struct {
    char name[SERVICE_NAME_LENGTH];
    int is_essential;  // 1 for essential, 0 for non-essential
} Service;

Service services[MAX_SERVICES];
int service_count = 0;

// Function declarations
void add_service(const char *name, int is_essential);
void list_services();
void optimize_boot_order();
void run_boot_optimizer();

int main() {
    run_boot_optimizer();
    return 0;
}

void add_service(const char *name, int is_essential) {
    if (service_count < MAX_SERVICES) {
        strncpy(services[service_count].name, name, SERVICE_NAME_LENGTH - 1);
        services[service_count].name[SERVICE_NAME_LENGTH - 1] = '\0';
        services[service_count].is_essential = is_essential;
        service_count++;
    } else {
        printf("Max service limit reached!\n");
    }
}

void list_services() {
    printf("\nCurrent Services:\n");
    for (int i = 0; i < service_count; i++) {
        printf("%d. %s [%s]\n", i + 1, services[i].name,
               services[i].is_essential ? "Essential" : "Non-Essential");
    }
}

void optimize_boot_order() {
    printf("\nOptimizing boot order...\n");
    // A simple logic to prioritize essential services
    for (int i = 0; i < service_count; i++) {
        for (int j = 0; j < service_count - i - 1; j++) {
            if (services[j].is_essential < services[j + 1].is_essential) {
                Service temp = services[j];
                services[j] = services[j + 1];
                services[j + 1] = temp;
            }
        }
    }
    printf("Boot order optimized!\n");
}

void run_boot_optimizer() {
    printf("Welcome to the Boot Optimizer!\n");

    // Adding services (for demonstration)
    add_service("Network Manager", 1);
    add_service("Sound Configuration", 0);
    add_service("Display Manager", 1);
    add_service("Bluetooth Service", 0);
    add_service("Logging Service", 0);
    add_service("Firewall", 1);
    add_service("Scheduler", 0);
    
    while (1) {
        list_services();

        printf("\nOptions:\n");
        printf("1. Optimize Boot Order\n");
        printf("2. Add Service\n");
        printf("3. Exit\n");
        printf("Choose an option: ");
        
        int option;
        scanf("%d", &option);
        
        if (option == 1) {
            optimize_boot_order();
        } else if (option == 2) {
            char name[SERVICE_NAME_LENGTH];
            int is_essential;
            printf("Enter service name: ");
            scanf("%s", name);
            printf("Is it essential? (1 for Yes, 0 for No): ");
            scanf("%d", &is_essential);
            add_service(name, is_essential);
        } else if (option == 3) {
            printf("Exiting Boot Optimizer...\n");
            break;
        } else {
            printf("Invalid option! Please try again.\n");
        }
    }
}