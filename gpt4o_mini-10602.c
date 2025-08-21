//GPT-4o-mini DATASET v1.0 Category: Network Topology Mapper ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 100
#define MAX_NAME_LEN 30

typedef struct {
    char name[MAX_NAME_LEN];
    int connections[MAX_DEVICES];
    int connectionCount;
} Device;

Device devices[MAX_DEVICES];
int deviceCount = 0;

void addDevice(char *name) {
    if (deviceCount >= MAX_DEVICES) {
        printf("Maximum device limit reached.\n");
        return;
    }
    strncpy(devices[deviceCount].name, name, MAX_NAME_LEN);
    devices[deviceCount].connectionCount = 0;
    deviceCount++;
    printf("Device '%s' added successfully.\n", name);
}

void connectDevices(char *name1, char *name2) {
    int index1 = -1, index2 = -1;

    for (int i = 0; i < deviceCount; i++) {
        if (strcmp(devices[i].name, name1) == 0) {
            index1 = i;
        }
        if (strcmp(devices[i].name, name2) == 0) {
            index2 = i;
        }
    }

    if (index1 == -1 || index2 == -1) {
        printf("One or both devices not found.\n");
        return;
    }

    // Create connection
    devices[index1].connections[devices[index1].connectionCount++] = index2;
    devices[index2].connections[devices[index2].connectionCount++] = index1;
    printf("Connected '%s' and '%s'.\n", name1, name2);
}

void displayTopology() {
    printf("\n--- Network Topology ---\n");
    for (int i = 0; i < deviceCount; i++) {
        printf("Device: %s\n", devices[i].name);
        printf("Connected to: ");
        for (int j = 0; j < devices[i].connectionCount; j++) {
            printf("%s ", devices[devices[i].connections[j]].name);
        }
        printf("\n");
    }
}

int main() {
    char command[50];
    char name1[MAX_NAME_LEN], name2[MAX_NAME_LEN];

    printf("Welcome to the Network Topology Mapper!\n");
    
    while (1) {
        printf("\nAvailable commands:\n");
        printf("1. Add Device\n");
        printf("2. Connect Devices\n");
        printf("3. Display Topology\n");
        printf("4. Exit\n");
        printf("Enter command: ");
        fgets(command, sizeof(command), stdin);
        
        switch (command[0]) {
            case '1':
                printf("Enter device name: ");
                fgets(name1, sizeof(name1), stdin);
                name1[strcspn(name1, "\n")] = 0; // Remove newline
                addDevice(name1);
                break;
            case '2':
                printf("Enter first device name: ");
                fgets(name1, sizeof(name1), stdin);
                name1[strcspn(name1, "\n")] = 0; // Remove newline
                printf("Enter second device name: ");
                fgets(name2, sizeof(name2), stdin);
                name2[strcspn(name2, "\n")] = 0; // Remove newline
                connectDevices(name1, name2);
                break;
            case '3':
                displayTopology();
                break;
            case '4':
                printf("Exiting...\n");
                exit(0);
                break;
            default:
                printf("Invalid command. Please try again.\n");
                break;
        }
    }

    return 0;
}