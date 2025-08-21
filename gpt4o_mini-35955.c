//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SERVICES 100
#define SERVICE_NAME_LENGTH 50

typedef struct {
    char name[SERVICE_NAME_LENGTH];
    int is_active;
} Service;

void check_services(Service *services, int *count) {
    FILE *fp = popen("systemctl list-units --type=service --no-pager", "r");
    if (fp == NULL) {
        perror("Failed to run command");
        exit(1);
    }

    char buffer[256];
    *count = 0;

    while (fgets(buffer, sizeof(buffer), fp) != NULL) {
        if (strncmp(buffer, "●", 2) == 0) {
            sscanf(buffer, "● %49s", services[*count].name);
            services[*count].is_active = 1;
            (*count)++;
        } else if (strchr(buffer, '.')) {
            sscanf(buffer, "%49s", services[*count].name);
            services[*count].is_active = 0;
            (*count)++;
        }
    }

    pclose(fp);
}

void print_services(Service *services, int count) {
    printf("\nDetected Services:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - %s\n", services[i].name, services[i].is_active ? "Active" : "Inactive");
    }
}

void suggest_optimizations(Service *services, int count) {
    printf("\nSuggested Optimizations:\n");
    for (int i = 0; i < count; i++) {
        if (services[i].is_active) {
            printf("Consider disabling the active service: %s\n", services[i].name);
        } else {
            printf("Service %s is inactive, no changes necessary.\n", services[i].name);
        }
    }
}

int clean_temp_files() {
    printf("\nCleaning up temporary files...\n");
    int status = system("rm -rf /tmp/*");
    return status;
}

void modify_kernel_parameters() {
    printf("\nCurrent Kernel Parameters:\n");
    system("sysctl -a");

    char command[100];
    printf("Do you want to change a kernel parameter? (yes/no): ");
    char response[4];
    scanf("%3s", response);

    if (strcmp(response, "yes") == 0) {
        printf("Enter the sysctl parameter (e.g., vm.swappiness) to modify: ");
        char parameter[50];
        scanf("%s", parameter);

        printf("Enter the new value: ");
        char value[20];
        scanf("%s", value);

        snprintf(command, sizeof(command), "sysctl -w %s=%s", parameter, value);
        system(command);
    }
}

int main() {
    printf("=== Linux Boot Optimizer ===\n");

    Service services[MAX_SERVICES];
    int service_count = 0;

    // Step 1: Check current services
    check_services(services, &service_count);
    print_services(services, service_count);
    
    // Step 2: Suggest optimizations
    suggest_optimizations(services, service_count);
    
    // Step 3: Clean temporary files
    if (clean_temp_files() == 0) {
        printf("Temporary files cleaned successfully.\n");
    } else {
        printf("Error occurred while cleaning temporary files.\n");
    }

    // Step 4: Modify kernel parameters
    modify_kernel_parameters();

    printf("=== Boot Optimization Complete ===\n");
    return 0;
}