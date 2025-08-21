//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 20

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    int is_on;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char *name) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, name, DEVICE_NAME_LENGTH);
        devices[device_count].is_on = 0; // Device starts off
        device_count++;
        printf("Added device: %s\n", name);
    } else {
        printf("Device limit reached! Cannot add more devices.\n");
    }
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].is_on = !devices[i].is_on;
            printf("%s is now %s\n", name, devices[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void list_devices() {
    printf("Smart Home Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s - %s\n", devices[i].name, devices[i].is_on ? "ON" : "OFF");
    }
}

void schedule_device(const char *name, const char *time_str) {
    struct tm tm;
    strptime(time_str, "%H:%M", &tm);
    
    // Calculate time difference
    time_t now = time(NULL);
    tm.tm_year = localtime(&now)->tm_year;
    tm.tm_mon = localtime(&now)->tm_mon;
    tm.tm_mday = localtime(&now)->tm_mday;
    time_t schedule_time = mktime(&tm);
    
    if (schedule_time < now) {
        printf("Scheduled time is in the past!\n");
        return;
    }

    printf("Scheduling %s to turn ON at %s\n", name, time_str);
    sleep(difftime(schedule_time, now)); // Wait until scheduled time
    toggle_device(name); // Turn the device ON
}

void control_device() {
    char command[50];
    printf("Enter command (ADD, TOGGLE, LIST, SCHEDULE, EXIT): ");
    while (1) {
        printf("> ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = '\0'; // Remove newline character

        if (strcmp(command, "ADD") == 0) {
            char device_name[DEVICE_NAME_LENGTH];
            printf("Enter device name: ");
            fgets(device_name, sizeof(device_name), stdin);
            device_name[strcspn(device_name, "\n")] = '\0'; // Remove newline character
            add_device(device_name);
        } else if (strcmp(command, "TOGGLE") == 0) {
            char device_name[DEVICE_NAME_LENGTH];
            printf("Enter device name: ");
            fgets(device_name, sizeof(device_name), stdin);
            device_name[strcspn(device_name, "\n")] = '\0'; // Remove newline character
            toggle_device(device_name);
        } else if (strcmp(command, "LIST") == 0) {
            list_devices();
        } else if (strcmp(command, "SCHEDULE") == 0) {
            char device_name[DEVICE_NAME_LENGTH], time_str[6];
            printf("Enter device name: ");
            fgets(device_name, sizeof(device_name), stdin);
            device_name[strcspn(device_name, "\n")] = '\0'; // Remove newline character
            printf("Enter time (HH:MM): ");
            fgets(time_str, sizeof(time_str), stdin);
            time_str[strcspn(time_str, "\n")] = '\0'; // Remove newline character
            schedule_device(device_name, time_str);
        } else if (strcmp(command, "EXIT") == 0) {
            break;
        } else {
            printf("Unknown command! Try again.\n");
        }
    }
}

int main() {
    printf("Welcome to the Smart Home Automation System!\n");
    control_device();
    return 0;
}