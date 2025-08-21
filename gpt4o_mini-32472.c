//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_DEVICES 10
#define NAME_LENGTH 50

typedef enum {
    OFF,
    ON,
    DIMMED
} State;

typedef struct {
    char name[NAME_LENGTH];
    State state;
    int brightness;  // 0 to 100 for dimmable devices
} Device;

typedef struct {
    Device devices[MAX_DEVICES];
    int device_count;
} SmartHome;

void init_smart_home(SmartHome* home) {
    home->device_count = 0;
}

void add_device(SmartHome* home, const char* name) {
    if (home->device_count < MAX_DEVICES) {
        strncpy(home->devices[home->device_count].name, name, NAME_LENGTH);
        home->devices[home->device_count].state = OFF;
        home->devices[home->device_count].brightness = 0;
        home->device_count++;
    } else {
        printf("Device limit reached!\n");
    }
}

void set_device_state(SmartHome* home, const char* name, State state, int brightness) {
    for (int i = 0; i < home->device_count; i++) {
        if (strcmp(home->devices[i].name, name) == 0) {
            home->devices[i].state = state;
            if (state == DIMMED) {
                home->devices[i].brightness = brightness > 100 ? 100 : (brightness < 0 ? 0 : brightness);
            }
            printf("Set %s to %s with brightness %d\n", name,
                   state == OFF ? "OFF" : state == ON ? "ON" : "DIMMED",
                   home->devices[i].brightness);
            return;
        }
    }
    printf("Device %s not found!\n", name);
}

void display_devices(const SmartHome* home) {
    printf("Current Device States:\n");
    for (int i = 0; i < home->device_count; i++) {
        printf("- %s: %s", home->devices[i].name,
               home->devices[i].state == OFF ? "OFF" : 
               home->devices[i].state == ON ? "ON" : "DIMMED");
        if (home->devices[i].state == DIMMED) {
            printf(" (Brightness: %d)", home->devices[i].brightness);
        }
        printf("\n");
    }
}

void timer_function(const SmartHome* home) {
    time_t now;
    while (1) {
        time(&now);
        printf("Current Time: %s", ctime(&now)); 
        display_devices(home);
        sleep(5);
    }
}

int main() {
    SmartHome home;
    init_smart_home(&home);
    
    add_device(&home, "Living Room Light");
    add_device(&home, "Bedroom Light");
    add_device(&home, "Kitchen Light");
    
    set_device_state(&home, "Living Room Light", ON, 0);
    set_device_state(&home, "Bedroom Light", DIMMED, 50);
    set_device_state(&home, "Kitchen Light", OFF, 0);
    
    // Start the timer in a separate process/thread if desired
    // For simplicity, just loop here
    timer_function(&home);
    
    return 0;
}