//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_DEVICES 10
#define MAX_EVENTS 100

typedef enum {
    DEVICE_TYPE_LIGHT,
    DEVICE_TYPE_SWITCH,
    DEVICE_TYPE_SENSOR
} device_type_t;

typedef enum {
    EVENT_TYPE_ON,
    EVENT_TYPE_OFF,
    EVENT_TYPE_MOTION_DETECTED
} event_type_t;

typedef struct {
    char name[32];
    device_type_t type;
    bool state;
} device_t;

typedef struct {
    event_type_t type;
    device_t *device;
} event_t;

device_t devices[MAX_DEVICES];
event_t events[MAX_EVENTS];

int num_devices = 0;
int num_events = 0;

void add_device(char *name, device_type_t type, bool state) {
    if (num_devices >= MAX_DEVICES) {
        return;
    }

    strcpy(devices[num_devices].name, name);
    devices[num_devices].type = type;
    devices[num_devices].state = state;

    num_devices++;
}

void add_event(event_type_t type, device_t *device) {
    if (num_events >= MAX_EVENTS) {
        return;
    }

    events[num_events].type = type;
    events[num_events].device = device;

    num_events++;
}

void process_events() {
    for (int i = 0; i < num_events; i++) {
        event_t *event = &events[i];

        switch (event->type) {
            case EVENT_TYPE_ON:
                event->device->state = true;
                break;
            case EVENT_TYPE_OFF:
                event->device->state = false;
                break;
            case EVENT_TYPE_MOTION_DETECTED:
                // Do something with the motion detection event
                break;
        }
    }
}

void print_devices() {
    for (int i = 0; i < num_devices; i++) {
        device_t *device = &devices[i];

        printf("%s: %s\n", device->name, device->state ? "On" : "Off");
    }
}

int main() {
    // Add some devices
    add_device("Living Room Light", DEVICE_TYPE_LIGHT, false);
    add_device("Kitchen Switch", DEVICE_TYPE_SWITCH, false);
    add_device("Motion Sensor", DEVICE_TYPE_SENSOR, false);

    // Add some events
    add_event(EVENT_TYPE_ON, &devices[0]);
    add_event(EVENT_TYPE_OFF, &devices[1]);
    add_event(EVENT_TYPE_MOTION_DETECTED, &devices[2]);

    // Process the events
    process_events();

    // Print the devices
    print_devices();

    return 0;
}