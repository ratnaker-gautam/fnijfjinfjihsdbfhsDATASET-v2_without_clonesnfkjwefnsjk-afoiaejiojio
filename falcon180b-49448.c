//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define SENSOR_INTERVAL_SECONDS 5

// Struct to hold sensor information
typedef struct {
    char name[50];
    double temperature;
    time_t last_update;
} Sensor;

// Function to initialize a sensor with default values
void init_sensor(Sensor* sensor) {
    strcpy(sensor->name, "Unknown");
    sensor->temperature = 0;
    sensor->last_update = 0;
}

// Function to read temperature from a sensor and update its information
void read_sensor(Sensor* sensor) {
    printf("Reading temperature from %s...\n", sensor->name);
    sensor->temperature = rand() % 100; // Simulate random temperature readings
    sensor->last_update = time(NULL);
}

// Function to print sensor information
void print_sensor(Sensor* sensor) {
    printf("Sensor name: %s\n", sensor->name);
    printf("Temperature: %.2f °C\n", sensor->temperature);
    printf("Last update: %s\n\n", ctime(&sensor->last_update));
}

// Function to update all sensors and print their information
void update_sensors(Sensor sensors[]) {
    time_t current_time = time(NULL);

    for (int i = 0; i < MAX_SENSORS; i++) {
        if (sensors[i].last_update == 0 || difftime(current_time, sensors[i].last_update) >= SENSOR_INTERVAL_SECONDS) {
            read_sensor(&sensors[i]);
        }
        print_sensor(&sensors[i]);
    }
}

int main() {
    srand(time(NULL));

    Sensor sensors[MAX_SENSORS];

    // Initialize sensors with default values
    for (int i = 0; i < MAX_SENSORS; i++) {
        init_sensor(&sensors[i]);
    }

    // Update and print sensor information every 5 seconds
    while (1) {
        update_sensors(sensors);
        sleep(SENSOR_INTERVAL_SECONDS);
    }

    return 0;
}