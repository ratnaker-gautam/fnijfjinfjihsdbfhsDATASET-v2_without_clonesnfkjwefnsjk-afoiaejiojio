//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 20

typedef enum {
    OFF,
    ON
} DeviceState;

typedef struct {
    char name[NAME_LENGTH];
    DeviceState state;
    int schedule_hour;
    int schedule_minute;
} SmartDevice;

void initializeDevices(SmartDevice devices[], int count);
void printDevices(SmartDevice devices[], int count);
void toggleDevice(SmartDevice *device);
void scheduleDevice(SmartDevice *device, int hour, int minute);
void checkScheduledDevices(SmartDevice devices[], int count);

int main() {
    SmartDevice devices[MAX_DEVICES];
    char command[50];
    int hour, minute;

    initializeDevices(devices, MAX_DEVICES);
    
    while (1) {
        printf("Enter command (toggle/schedule/print/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline
        
        if (strcmp(command, "print") == 0) {
            printDevices(devices, MAX_DEVICES);
        } else if (strcmp(command, "toggle") == 0) {
            int device_index;
            printf("Enter device index to toggle (0-%d): ", MAX_DEVICES - 1);
            scanf("%d", &device_index);
            getchar();  // consume newline
            if (device_index >= 0 && device_index < MAX_DEVICES) {
                toggleDevice(&devices[device_index]);
            } else {
                printf("Invalid index!\n");
            }
        } else if (strcmp(command, "schedule") == 0) {
            int device_index;
            printf("Enter device index to schedule (0-%d): ", MAX_DEVICES - 1);
            scanf("%d", &device_index);
            printf("Enter schedule time (hour and minute): ");
            scanf("%d %d", &hour, &minute);
            getchar();  // consume newline
            if (device_index >= 0 && device_index < MAX_DEVICES) {
                scheduleDevice(&devices[device_index], hour, minute);
            } else {
                printf("Invalid index!\n");
            }
        } else if (strcmp(command, "exit") == 0) {
            printf("Exiting program...\n");
            break;
        } else {
            printf("Unknown command!\n");
        }

        checkScheduledDevices(devices, MAX_DEVICES);
    }

    return 0;
}

void initializeDevices(SmartDevice devices[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(devices[i].name, NAME_LENGTH, "Device_%d", i);
        devices[i].state = OFF;
        devices[i].schedule_hour = -1;    // No schedule set
        devices[i].schedule_minute = -1;  // No schedule set
    }
}

void printDevices(SmartDevice devices[], int count) {
    printf("\nSmart Home Devices:\n");
    for (int i = 0; i < count; i++) {
        printf("%d. %s - %s (Scheduled: %02d:%02d)\n", 
                i, 
                devices[i].name, 
                devices[i].state == ON ? "ON" : "OFF",
                devices[i].schedule_hour, 
                devices[i].schedule_minute);
    }
    printf("\n");
}

void toggleDevice(SmartDevice *device) {
    device->state = (device->state == ON) ? OFF : ON;
    printf("%s toggled to %s.\n", device->name, device->state == ON ? "ON" : "OFF");
}

void scheduleDevice(SmartDevice *device, int hour, int minute) {
    device->schedule_hour = hour;
    device->schedule_minute = minute;
    printf("%s scheduled for %02d:%02d.\n", device->name, hour, minute);
}

void checkScheduledDevices(SmartDevice devices[], int count) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    
    int current_hour = tm_info->tm_hour;
    int current_minute = tm_info->tm_min;

    for (int i = 0; i < count; i++) {
        if (devices[i].schedule_hour == current_hour && 
            devices[i].schedule_minute == current_minute) {
                // Toggle the device at scheduled time
                toggleDevice(&devices[i]);
        }
    }
}