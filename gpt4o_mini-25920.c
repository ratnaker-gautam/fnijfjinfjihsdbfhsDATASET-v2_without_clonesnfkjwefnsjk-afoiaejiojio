//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 50

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    int is_on;
    int brightness; // For lights, scale 0-100
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char* name) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].is_on = 0;
        devices[device_count].brightness = 0;
        device_count++;
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void toggle_device(int index) {
    if (index < 0 || index >= device_count) {
        printf("Invalid device index.\n");
        return;
    }
    devices[index].is_on = !devices[index].is_on;
    printf("Device \"%s\" is now %s.\n", devices[index].name, devices[index].is_on ? "ON" : "OFF");
}

void set_brightness(int index, int brightness) {
    if (index < 0 || index >= device_count) {
        printf("Invalid device index.\n");
        return;
    }
    if (brightness >= 0 && brightness <= 100) {
        devices[index].brightness = brightness;
        printf("Device \"%s\" brightness set to %d%%.\n", devices[index].name, brightness);
    } else {
        printf("Brightness must be between 0 and 100.\n");
    }
}

void display_devices() {
    printf("\nSmart Home Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("Index: %d | Name: %s | Status: %s | Brightness: %d%%\n",
                i, devices[i].name, devices[i].is_on ? "ON" : "OFF", devices[i].brightness);
    }
}

void run_automation() {
    printf("\nRunning smart home automation...\n");
    for (int i = 0; i < device_count; i++) {
        if (devices[i].is_on) {
            if (strcmp(devices[i].name, "Living Room Light") == 0) {
                set_brightness(i, 75); // Adjust brightness for living room light
            }
            // Add conditions for other devices here
        }
    }
}

int main() {
    int choice, index, brightness;
    char name[DEVICE_NAME_LENGTH];

    // Adding some initial devices
    add_device("Living Room Light");
    add_device("Kitchen Light");
    add_device("Bedroom Fan");

    while (1) {
        printf("\n--- Smart Home Automation Menu ---\n");
        printf("1. Display Devices\n");
        printf("2. Toggle Device\n");
        printf("3. Set Device Brightness\n");
        printf("4. Run Automation\n");
        printf("5. Add Device\n");
        printf("6. Exit\n");
        printf("Choose an option: ");

        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                display_devices();
                break;
            case 2:
                printf("Enter device index to toggle: ");
                scanf("%d", &index);
                toggle_device(index);
                break;
            case 3:
                printf("Enter device index to set brightness: ");
                scanf("%d", &index);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                set_brightness(index, brightness);
                break;
            case 4:
                run_automation();
                break;
            case 5:
                printf("Enter new device name: ");
                scanf("%s", name);
                add_device(name);
                break;
            case 6:
                printf("Exiting smart home automation system. Goodbye!\n");
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
        sleep(1); // To slow down the loop for better readability
    }

    return 0;
}