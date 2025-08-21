//GPT-4o-mini DATASET v1.0 Category: System administration ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SERVICES 100
#define SERVICE_NAME_LENGTH 50

typedef struct {
    char name[SERVICE_NAME_LENGTH];
    char status[10];
} Service;

Service services[MAX_SERVICES];
int service_count = 0;

void load_services() {
    // Dummy service loading
    strcpy(services[0].name, "nginx");
    strcpy(services[0].status, "stopped");
    strcpy(services[1].name, "mysql");
    strcpy(services[1].status, "running");
    service_count = 2;  // We have two services for demonstration
}

void list_services() {
    printf("Loaded Services:\n");
    printf("%-20s %-10s\n", "Service Name", "Status");
    for (int i = 0; i < service_count; i++) {
        printf("%-20s %-10s\n", services[i].name, services[i].status);
    }
}

void start_service(const char *service_name) {
    for (int i = 0; i < service_count; i++) {
        if (strcmp(services[i].name, service_name) == 0) {
            if (strcmp(services[i].status, "running") == 0) {
                printf("Service %s is already running.\n", service_name);
            } else {
                printf("Starting service %s...\n", service_name);
                // Simulate starting the service
                sleep(1);
                strcpy(services[i].status, "running");
                printf("Service %s started successfully.\n", service_name);
            }
            return;
        }
    }
    printf("Service %s not found.\n", service_name);
}

void stop_service(const char *service_name) {
    for (int i = 0; i < service_count; i++) {
        if (strcmp(services[i].name, service_name) == 0) {
            if (strcmp(services[i].status, "stopped") == 0) {
                printf("Service %s is already stopped.\n", service_name);
            } else {
                printf("Stopping service %s...\n", service_name);
                // Simulate stopping the service
                sleep(1);
                strcpy(services[i].status, "stopped");
                printf("Service %s stopped successfully.\n", service_name);
            }
            return;
        }
    }
    printf("Service %s not found.\n", service_name);
}

void show_help() {
    printf("Usage:\n");
    printf("  list               Lists all available services\n");
    printf("  start <service>    Starts the specified service\n");
    printf("  stop <service>     Stops the specified service\n");
    printf("  help               Shows this help message\n");
    printf("  exit               Exits the program\n");
}

int main(int argc, char *argv[]) {
    char command[100];
    load_services();
    
    printf("Welcome to the Simple Service Manager\n");
    show_help();

    while (1) {
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0;  // Remove newline

        if (strcmp(command, "list") == 0) {
            list_services();
        } else if (strncmp(command, "start ", 6) == 0) {
            start_service(command + 6);
        } else if (strncmp(command, "stop ", 5) == 0) {
            stop_service(command + 5);
        } else if (strcmp(command, "help") == 0) {
            show_help();
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting.\n");
            break;
        } else {
            printf("Unknown command. Type 'help' for a list of commands.\n");
        }
    }

    return 0;
}