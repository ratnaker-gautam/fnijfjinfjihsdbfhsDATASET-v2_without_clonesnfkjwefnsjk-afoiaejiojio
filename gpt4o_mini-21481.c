//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 100
#define SERVICE_NAME_LEN 50

typedef struct {
    char name[SERVICE_NAME_LEN];
    int enabled; // 1 for enabled, 0 for disabled
} Service;

Service services[MAX_SERVICES];
int service_count = 0;

// Function to display the list of services
void display_services() {
    printf("\nAvailable Services:\n");
    for (int i = 0; i < service_count; i++) {
        printf("%d. %s [%s]\n", i + 1, services[i].name, services[i].enabled ? "Enabled" : "Disabled");
    }
}

// Function to toggle service state
void toggle_service(int index) {
    if (index >= 0 && index < service_count) {
        services[index].enabled = !services[index].enabled;
        printf("Service '%s' has been %s\n", services[index].name, services[index].enabled ? "enabled" : "disabled");
    } else {
        printf("Invalid service index!\n");
    }
}

// Function to demo optimization process (mock)
void optimize_boot() {
    printf("Optimizing boot process...\n");
    for (int i = 0; i < service_count; i++) {
        if (services[i].enabled) {
            // Here we could have logic to delay enabling services for optimization
            printf("Starting service: %s\n", services[i].name);
        }
    }
    printf("Boot optimization complete!\n");
}

void load_services() {
    // Mock data to simulate services
    strcpy(services[0].name, "NetworkManager");
    services[0].enabled = 1;

    strcpy(services[1].name, "cron");
    services[1].enabled = 1;

    strcpy(services[2].name, "ssh");
    services[2].enabled = 0;

    strcpy(services[3].name, "bluetooth");
    services[3].enabled = 1;

    service_count = 4;
}

void print_usage() {
    printf("Usage: boot_optimizer <command> [service_index]\n");
    printf("Commands:\n");
    printf("  list                  List all services\n");
    printf("  toggle <index>       Toggle the enabled state of the service\n");
    printf("  optimize             Optimize the boot sequence\n");
    printf("  exit                 Exit the program\n");
}

int main(int argc, char **argv) {
    load_services();
    char command[20];
    int index;

    if (argc > 1) {
        if (strcmp(argv[1], "list") == 0) {
            display_services();
        } else if (strcmp(argv[1], "toggle") == 0 && argc == 3) {
            index = atoi(argv[2]) - 1; // Convert to zero index
            toggle_service(index);
        } else if (strcmp(argv[1], "optimize") == 0) {
            optimize_boot();
        } else {
            print_usage();
        }
        return 0;
    }

    // Interactive mode
    while (1) {
        printf("\nEnter command (or 'exit' to quit): ");
        scanf("%s", command);

        if (strcmp(command, "list") == 0) {
            display_services();
        } else if (strcmp(command, "toggle") == 0) {
            printf("Enter service index to toggle: ");
            scanf("%d", &index);
            toggle_service(index - 1);  // Indexing from 0
        } else if (strcmp(command, "optimize") == 0) {
            optimize_boot();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting boot optimizer. Goodbye!\n");
            break;
        } else {
            print_usage();
        }
    }

    return 0;
}