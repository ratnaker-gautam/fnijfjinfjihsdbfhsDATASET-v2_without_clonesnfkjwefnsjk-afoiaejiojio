//GPT-4o-mini DATASET v1.0 Category: Smart home automation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdbool.h>

#define TEMP_THRESHOLD 22.0   // Temperature threshold in Celsius
#define LIGHT_THRESHOLD 300    // Ambient light threshold in lux

typedef struct {
    float temperature;
    int light_level;
} SensorData;

typedef struct {
    bool lights_on;
    bool heating_on;
} ControlState;

void read_sensors(SensorData *sensor_data) {
    // Simulate reading sensor data
    sensor_data->temperature = (rand() % 40); // Random temperature between 0 and 39 degrees
    sensor_data->light_level = rand() % 500; // Random light level between 0 and 499 lux
}

void update_controls(SensorData *sensor_data, ControlState *control_state) {
    // Determine lighting control
    if (sensor_data->light_level < LIGHT_THRESHOLD) {
        control_state->lights_on = true; // Turn on lights if too dark
    } else {
        control_state->lights_on = false; // Turn off lights if enough light
    }

    // Determine heating control
    if (sensor_data->temperature < TEMP_THRESHOLD) {
        control_state->heating_on = true; // Turn on heating if temperature is low
    } else {
        control_state->heating_on = false; // Turn off heating if temperature is sufficient
    }
}

void display_status(ControlState *control_state) {
    printf("Control Status:\n");
    printf("Lights are %s.\n", control_state->lights_on ? "ON" : "OFF");
    printf("Heating is %s.\n", control_state->heating_on ? "ON" : "OFF");
    printf("==================================\n");
}

int main() {
    SensorData sensor_data;
    ControlState control_state = {false, false};

    // Seed the random number generator
    srand(time(NULL));

    while (1) {
        read_sensors(&sensor_data);
        printf("Sensor Readings: Temperature = %.2f°C, Light Level = %d lux\n", 
                sensor_data.temperature, sensor_data.light_level);
        
        update_controls(&sensor_data, &control_state);
        display_status(&control_state);

        // Sleep for 2 seconds before the next iteration
        sleep(2);
    }

    return 0;
}