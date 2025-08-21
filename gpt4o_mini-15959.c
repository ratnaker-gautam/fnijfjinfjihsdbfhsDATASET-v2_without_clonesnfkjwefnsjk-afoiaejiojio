//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 30

typedef enum {
    OFF,
    ON
} State;

typedef struct {
    char name[NAME_LENGTH];
    State state;
} SmartDevice;

typedef struct {
    SmartDevice devices[MAX_DEVICES];
    int device_count;
} SmartHome;

void initialize_smart_home(SmartHome* home) {
    home->device_count = 0;
}

void add_device(SmartHome* home, const char* name) {
    if (home->device_count < MAX_DEVICES) {
        strncpy(home->devices[home->device_count].name, name, NAME_LENGTH - 1);
        home->devices[home->device_count].name[NAME_LENGTH - 1] = '\0';
        home->devices[home->device_count].state = OFF;
        home->device_count++;
    } else {
        printf("Device limit reached!\n");
    }
}

void toggle_device(SmartHome* home, const char* name) {
    for (int i = 0; i < home->device_count; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].state = (home->devices[i].state == OFF) ? ON : OFF;
            printf("Device '%s' turned %s\n", home->devices[i].name, 
                   (home->devices[i].state == ON) ? "ON" : "OFF");
            return;
        }
    }
    printf("Device '%s' not found!\n", name);
}

void status_report(SmartHome* home) {
    printf("Smart Home Status Report:\n");
    for (int i = 0; i < home->device_count; i++) {
        printf("Device: %s, State: %s\n", home->devices[i].name,
               (home->devices[i].state == ON) ? "ON" : "OFF");
    }
}

void schedule_device(SmartHome* home, const char* name, int hour, int minute) {
    time_t now = time(NULL);
    struct tm *local = localtime(&now);
    local->tm_hour = hour;
    local->tm_min = minute;
    local->tm_sec = 0;
    time_t scheduled_time = mktime(local);

    if (difftime(scheduled_time, now) < 0) {
        printf("Scheduled time is in the past!\n");
        return;
    }

    printf("Device '%s' will be toggled at %02d:%02d\n", name, hour, minute);

    sleep(difftime(scheduled_time, now));
    toggle_device(home, name);
}

int main() {
    SmartHome home;
    initialize_smart_home(&home);
    
    add_device(&home, "Living Room Light");
    add_device(&home, "Kitchen Light");
    add_device(&home, "Thermostat");
    add_device(&home, "Security Camera");
    add_device(&home, "Garage Door");

    status_report(&home);

    toggle_device(&home, "Kitchen Light");
    toggle_device(&home, "Security Camera");

    status_report(&home);

    // Schedule the Living Room Light to turn on at a specific time
    printf("Scheduling the Living Room Light to turn ON in 5 seconds...\n");
    sleep(5); // Wait for 5 seconds before the next command.
    schedule_device(&home, "Living Room Light", 12, 30); // Change the time to your current system time for testing

    return 0;
}