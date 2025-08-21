//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_DEVICES 10

typedef enum {
    OFF,
    ON,
    AUTO
} State;

typedef struct {
    char name[50];
    State state;
    int id;
} Device;

Device devices[MAX_DEVICES];
int device_count = 0;

void add_device(const char* name) {
    if (device_count < MAX_DEVICES) {
        strcpy(devices[device_count].name, name);
        devices[device_count].state = OFF;
        devices[device_count].id = device_count;
        device_count++;
        printf("Device %s added successfully!\n", name);
    } else {
        printf("Maximum device limit reached!\n");
    }
}

void switch_device(int id, State state) {
    if (id >= 0 && id < device_count) {
        devices[id].state = state;
        printf("Device %s switched %s.\n", devices[id].name, (state == ON) ? "ON" : "OFF");
    } else {
        printf("Device ID %d not found!\n", id);
    }
}

void list_devices() {
    printf("\n** Device List **\n");
    for (int i = 0; i < device_count; i++) {
        printf("ID: %d | Name: %s | State: %s\n", 
            devices[i].id, 
            devices[i].name, 
            (devices[i].state == ON) ? "ON" : "OFF");
    }
}

void automate_lights(int hour) {
    if (hour >= 6 && hour < 18) {
        for (int i = 0; i < device_count; i++) {
            if (strstr(devices[i].name, "Light")) {
                switch_device(devices[i].id, OFF);
            }
        }
    } else {
        for (int i = 0; i < device_count; i++) {
            if (strstr(devices[i].name, "Light")) {
                switch_device(devices[i].id, ON);
            }
        }
    }
}

void schedule_device(int id, int hour, State state) {
    if (id < 0 || id >= device_count) {
        printf("Invalid device ID!\n");
        return;
    }

    time_t t;
    struct tm *tm_info;

    time(&t);
    tm_info = localtime(&t);

    if (tm_info->tm_hour == hour) {
        switch_device(id, state);
    }
}

void setup() {
    add_device("Living Room Light");
    add_device("Kitchen Light");
    add_device("Bedroom Light");
    add_device("Heating System");
}

void control_loop() {
    int hour;
    while (1) {
        time_t t = time(NULL);
        struct tm *tm_info = localtime(&t);

        hour = tm_info->tm_hour;

        printf("\nCurrent Time: %02d:00 -- Input a device ID to toggle (or -1 to exit): ", hour);
        list_devices();
        
        int id;
        scanf("%d", &id);
        if (id == -1) break;

        printf("Toggle state (0 - OFF, 1 - ON, 2 - AUTO): ");
        int state_input;
        scanf("%d", &state_input);
        switch_device(id, (State)state_input);

        automate_lights(hour);

        // Schedule checking every minute
        sleep(60);
    }
}

int main() {
    setup();
    control_loop();
    return 0;
}