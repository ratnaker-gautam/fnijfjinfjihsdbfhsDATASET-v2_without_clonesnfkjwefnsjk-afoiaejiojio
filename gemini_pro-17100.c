//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENSORS 10

typedef struct {
    char name[32];
    float temperature;
    time_t last_update;
} sensor_t;

sensor_t sensors[MAX_SENSORS];
int num_sensors = 0;

void add_sensor(char *name, float temperature) {
    if (num_sensors >= MAX_SENSORS) {
        fprintf(stderr, "Error: too many sensors\n");
        return;
    }

    strcpy(sensors[num_sensors].name, name);
    sensors[num_sensors].temperature = temperature;
    sensors[num_sensors].last_update = time(NULL);
    num_sensors++;
}

void print_sensors() {
    for (int i = 0; i < num_sensors; i++) {
        printf("%s: %.2f°C\n", sensors[i].name, sensors[i].temperature);
    }
}

void update_sensors() {
    for (int i = 0; i < num_sensors; i++) {
        // Simulate a temperature reading
        sensors[i].temperature += (rand() % 10) / 10.0;
        sensors[i].last_update = time(NULL);
    }
}

void check_alarms() {
    for (int i = 0; i < num_sensors; i++) {
        if (sensors[i].temperature > 30.0) {
            fprintf(stderr, "Warning: %s is %.2f°C\n", sensors[i].name, sensors[i].temperature);
        }
    }
}

int main() {
    // Add some sensors
    add_sensor("Living Room", 22.5);
    add_sensor("Kitchen", 24.0);
    add_sensor("Bedroom", 19.0);

    // Start the main loop
    while (1) {
        // Update the sensors
        update_sensors();

        // Print the sensors
        print_sensors();

        // Check for alarms
        check_alarms();

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}