//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMP_SENSORS 10
#define TEMP_SENSOR_INVALID -1

// Struct for temperature sensor data
typedef struct {
    int sensor_id;
    float temperature;
} TemperatureSensorData;

// Function prototypes
int initialize_temperature_sensors(TemperatureSensorData* sensors, int num_sensors);
int read_temperature_sensors(TemperatureSensorData* sensors, int num_sensors);
void print_temperature_sensors(TemperatureSensorData* sensors, int num_sensors);

int main() {
    TemperatureSensorData sensors[MAX_TEMP_SENSORS];
    int num_sensors = 0;

    // Initialize temperature sensors
    if (initialize_temperature_sensors(sensors, MAX_TEMP_SENSORS) == -1) {
        printf("Error initializing temperature sensors.\n");
        return 1;
    }

    num_sensors = initialize_temperature_sensors(sensors, MAX_TEMP_SENSORS);

    while (1) {
        read_temperature_sensors(sensors, num_sensors);
        print_temperature_sensors(sensors, num_sensors);
        sleep(5);
    }

    return 0;
}

int initialize_temperature_sensors(TemperatureSensorData* sensors, int num_sensors) {
    int i;

    for (i = 0; i < num_sensors; i++) {
        sensors[i].sensor_id = i;
        sensors[i].temperature = TEMP_SENSOR_INVALID;
    }

    return num_sensors;
}

int read_temperature_sensors(TemperatureSensorData* sensors, int num_sensors) {
    int i;

    for (i = 0; i < num_sensors; i++) {
        sensors[i].temperature = rand() % 100; // Simulate random temperature reading
    }

    return 0;
}

void print_temperature_sensors(TemperatureSensorData* sensors, int num_sensors) {
    int i;

    for (i = 0; i < num_sensors; i++) {
        if (sensors[i].temperature!= TEMP_SENSOR_INVALID) {
            printf("Temperature sensor %d: %.2f°C\n", sensors[i].sensor_id, sensors[i].temperature);
        } else {
            printf("Temperature sensor %d: Invalid\n", sensors[i].sensor_id);
        }
    }
}