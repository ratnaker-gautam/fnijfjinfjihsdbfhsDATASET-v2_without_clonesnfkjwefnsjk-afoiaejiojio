//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LEN 50

typedef enum {
    OFF,
    ON
} DeviceState;

typedef struct {
    char name[NAME_LEN];
    DeviceState state;
} SmartDevice;

SmartDevice devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char *name) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, name, NAME_LEN);
        devices[device_count].state = OFF;
        device_count++;
        printf("Added device: %s\n", name);
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].state = (devices[i].state == OFF) ? ON : OFF;
            printf("Toggled device: %s, new state: %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void show_devices() {
    printf("Smart Home Devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf(" - %s: %s\n", devices[i].name, devices[i].state == ON ? "ON" : "OFF");
    }
}

void schedule_device(const char *name, int hours, int minutes) {
    time_t now;
    time(&now);
    struct tm *local_time = localtime(&now);
    
    int target_hour = (local_time->tm_hour + hours) % 24;
    int target_minute = (local_time->tm_min + minutes) % 60;

    while (1) {
        time(&now);
        local_time = localtime(&now);
        
        if (local_time->tm_hour == target_hour && local_time->tm_min == target_minute) {
            toggle_device(name);
            break;
        }
        sleep(30);
    }
}

void command_line_interface() {
    char command[100];
    while (1) {
        printf("Enter command (add/toggle/show/schedule/exit): ");
        fgets(command, sizeof(command), stdin);
        command[strcspn(command, "\n")] = 0; // Remove trailing newline
       
        if (strcmp(command, "exit") == 0) {
            break;
        } else if (strncmp(command, "add ", 4) == 0) {
            add_device(command + 4);
        } else if (strncmp(command, "toggle ", 7) == 0) {
            toggle_device(command + 7);
        } else if (strcmp(command, "show") == 0) {
            show_devices();
        } else if (strncmp(command, "schedule ", 9) == 0) {
            char device_name[NAME_LEN];
            int hours, minutes;
            sscanf(command + 9, "%s %d %d", device_name, &hours, &minutes);
            if (hours >= 0 && minutes >= 0 && minutes < 60) {
                printf("Scheduling %s to toggle in %d hour(s) and %d minute(s).\n", device_name, hours, minutes);
                schedule_device(device_name, hours, minutes);
            } else {
                printf("Invalid schedule format. Please provide valid hours and minutes.\n");
            }
        } else {
            printf("Unknown command.\n");
        }
    }
}

int main() {
    printf("Welcome to the Smart Home Automation System!\n");
    command_line_interface();
    printf("Exiting Smart Home Automation System. Goodbye!\n");
    return 0;
}