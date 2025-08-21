//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 50

typedef enum {OFF, ON} State;

typedef struct {
    char name[NAME_LENGTH];
    State state;
    int priority; // Priority can be used for automation rules
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char *name, int priority) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].state = OFF;
        devices[device_count].priority = priority;
        device_count++;
        printf("Device %s added successfully!\n", name);
    } else {
        printf("Device limit reached! Unable to add %s\n", name);
    }
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            printf("Device %s is now %s\n", name, (devices[i].state == OFF) ? "OFF" : "ON");
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void list_devices() {
    printf("List of Smart Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s - %s\n", devices[i].name, (devices[i].state == OFF) ? "OFF" : "ON");
    }
}

void setup_schedule(const char *device_name, int hour_on, int hour_off) {
    printf("Scheduled %s to turn ON at %02d:00 and OFF at %02d:00\n", device_name, hour_on, hour_off);
    time_t rawtime;
    struct tm *timeinfo;

    // Main loop for handling device scheduling
    while (1) {
        time(&rawtime);
        timeinfo = localtime(&rawtime);

        if (timeinfo->tm_hour == hour_on && timeinfo->tm_min == 0) {
            toggle_device(device_name);
            sleep(60); // Wait a minute to avoid multiple toggles
        }
        
        if (timeinfo->tm_hour == hour_off && timeinfo->tm_min == 0) {
            toggle_device(device_name);
            sleep(60); // Wait a minute to avoid multiple toggles
        }
        sleep(1); // Check every second
    }
}

int main() {
    int choice, priority;
    char device_name[NAME_LENGTH];
    
    // Setup Initial Devices
    add_device("Living Room Light", 1);
    add_device("Thermostat", 2);
    add_device("Security Camera", 3);

    while (1) {
        printf("\nSmart Home Automation System\n");
        printf("1. List Devices\n");
        printf("2. Toggle Device\n");
        printf("3. Add Device\n");
        printf("4. Setup Schedule\n");
        printf("5. Exit\n");
        printf("Choose an option: ");
        scanf("%d", &choice);
        
        switch (choice) {
            case 1:
                list_devices();
                break;
            case 2:
                printf("Enter device name to toggle: ");
                scanf("%s", device_name);
                toggle_device(device_name);
                break;
            case 3:
                printf("Enter device name to add: ");
                scanf("%s", device_name);
                printf("Enter priority (1-5): ");
                scanf("%d", &priority);
                add_device(device_name, priority);
                break;
            case 4:
                printf("Enter device name to schedule: ");
                scanf("%s", device_name);
                int hour_on, hour_off;
                printf("Enter hour to turn ON (24h format): ");
                scanf("%d", &hour_on);
                printf("Enter hour to turn OFF (24h format): ");
                scanf("%d", &hour_off);
                setup_schedule(device_name, hour_on, hour_off);
                break;
            case 5:
                printf("Exiting Smart Home System...\n");
                exit(0);
            default:
                printf("Invalid choice! Please try again.\n");
        }
    }
    
    return 0;
}