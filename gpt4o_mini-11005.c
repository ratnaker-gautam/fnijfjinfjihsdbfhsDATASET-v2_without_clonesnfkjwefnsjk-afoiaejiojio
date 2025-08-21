//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 50

typedef struct {
    char name[NAME_LENGTH];
    int is_on;
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} SmartHome;

void initialize(SmartHome *home) {
    home->device_count = 0;
}

void addDevice(SmartHome *home, const char *name) {
    if (home->device_count < MAX_DEVICES) {
        strncpy(home->devices[home->device_count].name, name, NAME_LENGTH);
        home->devices[home->device_count].is_on = 0;
        home->device_count++;
        printf("Device '%s' added successfully.\n", name);
    } else {
        printf("Error: Maximum device limit reached.\n");
    }
}

void toggleDevice(SmartHome *home, const char *name) {
    for (int i = 0; i < home->device_count; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].is_on = !home->devices[i].is_on;
            printf("Device '%s' is turned %s.\n", name, home->devices[i].is_on ? "ON" : "OFF");
            return;
        }
    }
    printf("Error: Device '%s' not found.\n", name);
}

void status(SmartHome *home) {
    printf("Current Device Status:\n");
    for (int i = 0; i < home->device_count; i++) {
        printf("%s: %s\n", home->devices[i].name, home->devices[i].is_on ? "ON" : "OFF");
    }
}

void scheduleTask(SmartHome *home, const char *name, int hour, int minute) {
    struct tm *tm_info;
    time_t timer;

    time(&timer);
    tm_info = localtime(&timer);
    tm_info->tm_hour = hour;
    tm_info->tm_min = minute;
    tm_info->tm_sec = 0;
    
    time_t task_time = mktime(tm_info);

    if (task_time < timer) {
        printf("Error: Scheduled time is in the past.\n");
        return;
    }

    printf("Scheduled '%s' at %02d:%02d\n", name, hour, minute);
    while (1) {
        time(&timer);
        if (difftime(timer, task_time) >= 0) {
            toggleDevice(home, name);
            break;
        }
        sleep(1); // Check every second
    }
}

int main() {
    SmartHome myHome;
    initialize(&myHome);
    
    // Sample devices for testing
    addDevice(&myHome, "Living Room Light");
    addDevice(&myHome, "Kitchen Temperature");
    addDevice(&myHome, "Bedroom Fan");

    // Toggle devices to test
    toggleDevice(&myHome, "Living Room Light");
    toggleDevice(&myHome, "Kitchen Temperature");
    status(&myHome);

    // Scheduling a task after 10 seconds (for demonstration)
    printf("Scheduling a task...\n");
    sleep(10); // Wait before scheduling
    scheduleTask(&myHome, "Bedroom Fan", 12, 0);

    // Check status again to see the final state
    sleep(5); // Give time for task to complete
    status(&myHome);

    return 0;
}