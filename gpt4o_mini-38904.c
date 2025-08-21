//GPT-4o-mini DATASET v1.0 Category: System boot optimizer ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SERVICES 10
#define SERVICE_NAME_LENGTH 50

typedef struct {
    char name[SERVICE_NAME_LENGTH];
    int isEnabled;
    int startupTime; // in milliseconds
} Service;

// Function prototypes
void initializeServices(Service services[], int *serviceCount);
void displayServices(Service services[], int serviceCount);
void toggleService(Service services[], int serviceCount);
void calculateBootTime(Service services[], int serviceCount);
void cleanUp();

int main(void) {
    Service services[MAX_SERVICES];
    int serviceCount = 0;
    int choice;

    initializeServices(services, &serviceCount);

    while (1) {
        printf("\n--- Boot Optimizer ---\n");
        printf("1. Display Services\n");
        printf("2. Toggle Service\n");
        printf("3. Calculate Total Boot Time\n");
        printf("4. Exit\n");
        printf("Select an option: ");
        
        // Securely reading the user's choice
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                displayServices(services, serviceCount);
                break;
            case 2:
                toggleService(services, serviceCount);
                break;
            case 3:
                calculateBootTime(services, serviceCount);
                break;
            case 4:
                cleanUp();
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }
    return 0;
}

void initializeServices(Service services[], int *serviceCount) {
    // Initializing some mock services
    strcpy(services[(*serviceCount)++].name, "Network Service");
    services[*serviceCount - 1].isEnabled = 1;
    services[*serviceCount - 1].startupTime = 300;

    strcpy(services[(*serviceCount)++].name, "File System Check");
    services[*serviceCount - 1].isEnabled = 1;
    services[*serviceCount - 1].startupTime = 400;

    strcpy(services[(*serviceCount)++].name, "Graphics Driver");
    services[*serviceCount - 1].isEnabled = 1;
    services[*serviceCount - 1].startupTime = 500;

    strcpy(services[(*serviceCount)++].name, "Audio Driver");
    services[*serviceCount - 1].isEnabled = 1;
    services[*serviceCount - 1].startupTime = 200;

    strcpy(services[(*serviceCount)++].name, "Bluetooth Service");
    services[*serviceCount - 1].isEnabled = 0; // Disabled by default
    services[*serviceCount - 1].startupTime = 120;

    // Add more services as needed
}

void displayServices(Service services[], int serviceCount) {
    printf("\n--- List of Services ---\n");
    for (int i = 0; i < serviceCount; i++) {
        printf("%d. %s - %s (Startup Time: %d ms)\n", 
               i + 1, 
               services[i].name, 
               services[i].isEnabled ? "Enabled" : "Disabled", 
               services[i].startupTime);
    }
}

void toggleService(Service services[], int serviceCount) {
    int choice;
    printf("Select a service to toggle (1 - %d): ", serviceCount);
    scanf("%d", &choice);
    
    if (choice < 1 || choice > serviceCount) {
        printf("Invalid selection!\n");
        return;
    }

    choice--; // Adjust for zero-based index
    services[choice].isEnabled = !services[choice].isEnabled;
    printf("Service '%s' is now %s.\n", 
           services[choice].name, 
           services[choice].isEnabled ? "Enabled" : "Disabled");
}

void calculateBootTime(Service services[], int serviceCount) {
    int totalBootTime = 0;
    for (int i = 0; i < serviceCount; i++) {
        if (services[i].isEnabled) {
            totalBootTime += services[i].startupTime;
        }
    }
    printf("Total Boot Time: %d ms\n", totalBootTime);
}

void cleanUp() {
    // In a more complex application, release any allocated resources here
}