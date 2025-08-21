//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define DEVICE_NAME_LENGTH 30

typedef struct {
    char name[DEVICE_NAME_LENGTH];
    int power_state; // 0 - OFF, 1 - ON
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void initialize_devices() {
    for (int i = 0; i < MAX_DEVICES; i++) {
        devices[i].power_state = 0;
        snprintf(devices[i].name, DEVICE_NAME_LENGTH, "Device_%d", i + 1);
    }
}

void add_device(const char *name) {
    if (device_count < MAX_DEVICES) {
        strncpy(devices[device_count].name, name, DEVICE_NAME_LENGTH);
        devices[device_count].power_state = 0;
        device_count++;
        printf("Added %s to the system.\n", name);
    } else {
        printf("Device limit reached. Cannot add more devices.\n");
    }
}

void remove_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            for (int j = i; j < device_count - 1; j++) {
                devices[j] = devices[j + 1];
            }
            device_count--;
            printf("Removed %s from the system.\n", name);
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].power_state = !devices[i].power_state;
            printf("%s is now %s.\n", devices[i].name, devices[i].power_state ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void display_devices() {
    printf("Current smart home devices:\n");
    for (int i = 0; i < device_count; i++) {
        printf("%s - %s\n", devices[i].name, devices[i].power_state ? "ON" : "OFF");
    }
}

void set_device_state(const char *name, int state) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].power_state = state;
            printf("%s is now %s.\n", devices[i].name, state ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void schedule_device(const char *name, int day, int hour, int minute, int state) {
    struct tm time_to_trigger = {0};
    time_to_trigger.tm_year = 2023 - 1900; // adjusting year since tm_year is years since 1900
    time_to_trigger.tm_mon = 9 - 1; // September (zero based)
    time_to_trigger.tm_mday = day; // taking day from function
    time_to_trigger.tm_hour = hour; // taking hour from function
    time_to_trigger.tm_min = minute; // taking minute from function
    time_to_trigger.tm_isdst = -1; // let system determine daylight saving
    time_t trigger_time = mktime(&time_to_trigger);
    
    if (trigger_time == -1) {
        printf("Failed to create trigger time.\n");
        return;
    }

    printf("Scheduling %s to %s at %02d:%02d on %d\n", name,
           state ? "turn ON" : "turn OFF", hour, minute, day);

    while (1) {
        time_t current_time = time(NULL);
        if (current_time >= trigger_time) {
            set_device_state(name, state);
            break;
        }
        sleep(1); // Sleep for 1 second to avoid hogging CPU
    }
}

int main() {
    initialize_devices();
    add_device("Living_Room_Light");
    add_device("Kitchen_Light");
    add_device("Smart_Thermostat");
    add_device("Security_Camera");

    display_devices();

    toggle_device("Living_Room_Light");
    toggle_device("Kitchen_Light");

    printf("Scheduling devices:\n");
    schedule_device("Smart_Thermostat", 15, 14, 30, 1); // On at 2:30 PM on the 15th
    schedule_device("Security_Camera", 15, 14, 45, 0); // Off at 2:45 PM on the 15th

    remove_device("Kitchen_Light");
    display_devices();
    
    return 0;
}