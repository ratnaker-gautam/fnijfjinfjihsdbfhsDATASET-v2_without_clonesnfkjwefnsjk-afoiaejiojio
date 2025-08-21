//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 100
#define SERVICE_NAME_LEN 50

// Structure to represent a service and its status
typedef struct {
    char name[SERVICE_NAME_LEN];
    int enabled;
    int bootTime; // In milliseconds
} Service;

// Prototype declarations
void checkServices(Service services[], int *serviceCount);
void analyzeBootTime(Service services[], int serviceCount);
void suggestOptimizations(Service services[], int serviceCount);
void disableService(Service service);

int main() {
    Service services[MAX_SERVICES];
    int serviceCount = 0;

    // Check and populate the list of services
    checkServices(services, &serviceCount);

    // Analyze boot time based on services
    analyzeBootTime(services, serviceCount);

    // Suggest optimizations based on the analysis
    suggestOptimizations(services, serviceCount);

    return 0;
}

// Function to check active services
void checkServices(Service services[], int *serviceCount) {
    FILE *fp = popen("systemctl list-units --type=service --state=active", "r");
    if (!fp) {
        perror("Failed to run command");
        exit(1);
    }

    char line[256];
    while (fgets(line, sizeof(line), fp) != NULL) {
        char name[SERVICE_NAME_LEN];
        int bootTime;
        sscanf(line, "%*s %*s %s %*s %*s %*s %*s %d", name, &bootTime);
        
        strncpy(services[*serviceCount].name, name, SERVICE_NAME_LEN);
        services[*serviceCount].enabled = 1; // Assuming all listed services are enabled
        services[*serviceCount].bootTime = bootTime;
        (*serviceCount)++;
    }

    pclose(fp);
}

// Function to analyze total boot time
void analyzeBootTime(Service services[], int serviceCount) {
    int totalBootTime = 0;
    for (int i = 0; i < serviceCount; i++) {
        totalBootTime += services[i].bootTime;
    }

    printf("Total system boot time: %d ms\n", totalBootTime);
}

// Function to suggest optimizations
void suggestOptimizations(Service services[], int serviceCount) {
    printf("Optimizations suggestions:\n");
    for (int i = 0; i < serviceCount; i++) {
        if (services[i].bootTime > 100) { // Arbitrary threshold for slow services
            printf(" - Consider disabling %s (%d ms)\n", services[i].name, services[i].bootTime);
            disableService(services[i]);
        }
    }
}

// Function to disable a service
void disableService(Service service) {
    char command[100];
    snprintf(command, sizeof(command), "sudo systemctl disable %s", service.name);
    printf("Disabling %s...\n", service.name);
    int ret = system(command);
    if (ret == -1) {
        perror("Error disabling service");
    }
}