//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>

#define MAX_DEVICES 10

typedef enum {
    LIGHT, FAN, THERMOSTAT
} DeviceType;

typedef struct {
    char name[20];
    DeviceType type;
    int status; // 0 for OFF, 1 for ON
    int value;  // For temperature or fan speed
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void initialize_device(Device *device, const char *name, DeviceType type) {
    strncpy(device->name, name, sizeof(device->name));
    device->type = type;
    device->status = 0; // By default, devices are OFF
    device->value = 0;  // Default value is 0 (for temperature or speed)
}

void add_device(DeviceType type, const char *name) {
    if (device_count >= MAX_DEVICES) {
        printf("Maximum device limit reached!\n");
        return;
    }
    initialize_device(&devices[device_count], name, type);
    device_count++;
    printf("Device %s added.\n", name);
}

void toggle_device(const char *name) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            devices[i].status = !devices[i].status;
            printf("%s is now %s.\n", devices[i].name, devices[i].status ? "ON" : "OFF");
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void set_device_value(const char *name, int value) {
    for (int i = 0; i < device_count; i++) {
        if (strcmp(devices[i].name, name) == 0) {
            if (devices[i].type == THERMOSTAT) {
                devices[i].value = value;
                printf("Thermostat %s set to %d degrees.\n", devices[i].name, value);
            } else if (devices[i].type == FAN) {
                devices[i].value = value;
                printf("Fan %s set to speed %d.\n", devices[i].name, value);
            } else {
                printf("%s cannot have a variable value.\n", name);
            }
            return;
        }
    }
    printf("Device %s not found.\n", name);
}

void show_status() {
    printf("\nSmart Home Device Status:\n");
    for (int i = 0; i < device_count; i++) {
        printf("Device: %s, Type: %d, Status: %s, Value: %d\n",
               devices[i].name,
               devices[i].type,
               devices[i].status ? "ON" : "OFF",
               devices[i].value);
    }
}

int main() {
    add_device(LIGHT, "LivingRoomLight");
    add_device(FAN, "BedroomFan");
    add_device(THERMOSTAT, "MainThermostat");

    toggle_device("LivingRoomLight");
    toggle_device("BedroomFan");
    set_device_value("MainThermostat", 22);
    set_device_value("BedroomFan", 3); // Set speed to 3

    show_status();

    // Simulating some actions
    sleep(2);
    toggle_device("LivingRoomLight");
    set_device_value("MainThermostat", 24);

    show_status();

    // Cleanup before exiting
    printf("\nExiting Smart Home Automation System. Goodbye!\n");
    return 0;
}