//GPT-4o-mini DATASET v1.0 Category: Text processing ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <unistd.h>

#define BUFFER_SIZE 2048
#define MAX_INPUT_LENGTH 256
#define MAX_DEVICES 5

typedef struct {
    char name[50];
    char ipAddress[16];
    int status; // 0: offline, 1: online
} Device;

void clearScreen() {
    printf("\033[H\033[J");
}

void displayDevices(Device devices[], int count) {
    printf("\n🔌 Network Devices Status Report 🔌\n");
    printf("------------------------------------\n");
    printf("%-30s %-15s Status\n", "Device Name", "IP Address");
    printf("------------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%-30s %-15s ", devices[i].name, devices[i].ipAddress);
        printf(devices[i].status ? "🔵 Online\n" : "🔴 Offline\n");
    }
    printf("------------------------------------\n");
}

void addDevice(Device devices[], int *count) {
    if (*count >= MAX_DEVICES) {
        printf("🚫 Max device limit reached!\n");
        return;
    }

    Device newDevice;
    printf("Enter Device Name: ");
    fgets(newDevice.name, sizeof(newDevice.name), stdin);
    newDevice.name[strcspn(newDevice.name, "\n")] = '\0'; // Removing newline

    printf("Enter Device IP Address: ");
    fgets(newDevice.ipAddress, sizeof(newDevice.ipAddress), stdin);
    newDevice.ipAddress[strcspn(newDevice.ipAddress, "\n")] = '\0'; // Removing newline

    newDevice.status = 0; // Initially offline
    devices[*count] = newDevice;
    (*count)++;
    printf("📡 Device '%s' added!\n", newDevice.name);
}

void toggleDeviceStatus(Device devices[], int count) {
    char name[50];
    printf("Enter the Device Name to toggle status: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0'; // Removing newline

    for (int i = 0; i < count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status; // Toggle status
            printf("🔄 Status of '%s' changed to: %s\n", devices[i].name, devices[i].status ? "Online" : "Offline");
            return;
        }
    }
    
    printf("❌ Device '%s' not found!\n", name);
}

void removeDevice(Device devices[], int *count) {
    char name[50];
    printf("Enter the Device Name to remove: ");
    fgets(name, sizeof(name), stdin);
    name[strcspn(name, "\n")] = '\0'; // Removing newline

    for (int i = 0; i < *count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i] = devices[--(*count)]; // Move last device to current position
            printf("🗑️ Device '%s' removed!\n", name);
            return;
        }
    }
    
    printf("❌ Device '%s' not found!\n", name);
}

void runLoop() {
    Device devices[MAX_DEVICES];
    int count = 0;
    char choice[10];

    while (1) {
        clearScreen();
        displayDevices(devices, count);

        printf("✨ Cybertech Command Interface ✨\n");
        printf("1. Add Device\n");
        printf("2. Toggle Device Status\n");
        printf("3. Remove Device\n");
        printf("4. Exit\n");
        printf("Choose an option: ");
        
        fgets(choice, sizeof(choice), stdin);
        choice[strcspn(choice, "\n")] = '\0'; // Removing newline

        if (strcmp(choice, "1") == 0) {
            addDevice(devices, &count);
        } else if (strcmp(choice, "2") == 0) {
            toggleDeviceStatus(devices, count);
        } else if (strcmp(choice, "3") == 0) {
            removeDevice(devices, &count);
        } else if (strcmp(choice, "4") == 0) {
            printf("🚀 Exiting Cybertech Command Interface...\n");
            break;
        } else {
            printf("❗ Invalid option. Please try again.\n");
        }

        printf("Press Enter to continue...");
        getchar(); // Wait for user to press enter
    }
}

int main() {
    runLoop();
    return 0;
}