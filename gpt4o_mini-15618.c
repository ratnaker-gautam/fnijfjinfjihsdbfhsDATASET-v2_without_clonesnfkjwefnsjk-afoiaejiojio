//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 100

typedef struct {
    char name[30];
    char status[10];
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int count;
} SmartHome;

void initialize_home(SmartHome* home) {
    home->count = 0;
}

void add_device(SmartHome* home, const char* name) {
    if (home->count < MAX_DEVICES) {
        strncpy(home->devices[home->count].name, name, sizeof(home->devices[home->count].name) - 1);
        strncpy(home->devices[home->count].status, "OFF", 4);
        home->count++;
    } else {
        printf("Maximum number of devices reached!\n");
    }
}

void toggle_device(SmartHome* home, const char* name) {
    for (int i = 0; i < home->count; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            if (strcmp(home->devices[i].status, "OFF") == 0) {
                strncpy(home->devices[i].status, "ON", 3);
                printf("Ah, Watson! The %s is now ON.\n", name);
            } else {
                strncpy(home->devices[i].status, "OFF", 4);
                printf("I see, Watson. The %s is now OFF.\n", name);
            }
            return;
        }
    }
    printf("Alas, the %s device could not be found!\n", name);
}

void status_report(SmartHome* home) {
    printf("\nStatus Report:\n");
    for (int i = 0; i < home->count; i++) {
        printf("Device: %s - Status: %s\n", home->devices[i].name, home->devices[i].status);
    }
}

void delayed_action(SmartHome* home, const char* name, int seconds) {
    printf("Setting a delayed action for the %s to toggle in %d seconds...\n", name, seconds);
    sleep(seconds);
    toggle_device(home, name);
}

void mystery_of_the_flickering_light(SmartHome* home) {
    printf("My dear Watson, something is amiss with the flickering light!\n");
    toggle_device(home, "Living Room Light");
    delayed_action(home, "Living Room Light", 5);
}

int main() {
    SmartHome myHome;
    initialize_home(&myHome);

    add_device(&myHome, "Living Room Light");
    add_device(&myHome, "Kitchen Light");
    add_device(&myHome, "Smart Thermostat");

    status_report(&myHome);

    // A small adventure in automation.
    mystery_of_the_flickering_light(&myHome);

    status_report(&myHome);

    return 0;
}