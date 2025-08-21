//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_DEVICES 10

typedef struct {
    char name[30];
    int isOn;
    int brightness; // For lights, 0-100
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int deviceCount;
} SmartHome;

void initSmartHome(SmartHome *home) {
    home->deviceCount = 0;
}

void addDevice(SmartHome *home, const char *name) {
    if (home->deviceCount < MAX_DEVICES) {
        strcpy(home->devices[home->deviceCount].name, name);
        home->devices[home->deviceCount].isOn = 0;
        home->devices[home->deviceCount].brightness = 0;
        home->deviceCount++;
        printf("Device %s added!\n", name);
    } else {
        printf("Device limit reached!\n");
    }
}

void turnOnDevice(SmartHome *home, int index) {
    if (index >= 0 && index < home->deviceCount) {
        home->devices[index].isOn = 1;
        printf("%s is now ON.\n", home->devices[index].name);
    } else {
        printf("Device index out of range!\n");
    }
}

void turnOffDevice(SmartHome *home, int index) {
    if (index >= 0 && index < home->deviceCount) {
        home->devices[index].isOn = 0;
        printf("%s is now OFF.\n", home->devices[index].name);
    } else {
        printf("Device index out of range!\n");
    }
}

void setBrightness(SmartHome *home, int index, int brightness) {
    if (index >= 0 && index < home->deviceCount) {
        if (brightness >= 0 && brightness <= 100) {
            home->devices[index].brightness = brightness;
            printf("Brightness of %s set to %d%%.\n", home->devices[index].name, brightness);
        } else {
            printf("Brightness must be between 0 and 100!\n");
        }
    } else {
        printf("Device index out of range!\n");
    }
}

void displayDevices(SmartHome *home) {
    printf("Smart Home Devices:\n");
    for (int i = 0; i < home->deviceCount; i++) {
        printf("[%d] %s - %s, Brightness: %d%%\n",
               i,
               home->devices[i].name,
               home->devices[i].isOn ? "ON" : "OFF",
               home->devices[i].brightness);
    }
}

int main() {
    SmartHome myHome;
    initSmartHome(&myHome);

    addDevice(&myHome, "Living Room Light");
    addDevice(&myHome, "Kitchen Light");
    addDevice(&myHome, "Bedroom Thermostat");
    addDevice(&myHome, "Front Door Camera");

    int choice, index, brightness;

    while (1) {
        printf("\nSmart Home Automation Menu:\n");
        printf("1. Display Devices\n");
        printf("2. Turn On Device\n");
        printf("3. Turn Off Device\n");
        printf("4. Set Brightness\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayDevices(&myHome);
                break;
            case 2:
                printf("Enter device index to turn ON: ");
                scanf("%d", &index);
                turnOnDevice(&myHome, index);
                break;
            case 3:
                printf("Enter device index to turn OFF: ");
                scanf("%d", &index);
                turnOffDevice(&myHome, index);
                break;
            case 4:
                printf("Enter device index to set brightness: ");
                scanf("%d", &index);
                printf("Enter brightness (0-100): ");
                scanf("%d", &brightness);
                setBrightness(&myHome, index, brightness);
                break;
            case 5:
                printf("Exiting Smart Home Automation.\n");
                exit(0);
            default:
                printf("Invalid option! Please try again.\n");
        }
    }

    return 0;
}