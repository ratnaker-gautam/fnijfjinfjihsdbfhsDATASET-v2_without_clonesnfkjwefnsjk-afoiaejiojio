//GEMINI-pro DATASET v1.0 Category: Smart home automation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>

// Define the number of sensors and actuators
#define NUM_SENSORS 3
#define NUM_ACTUATORS 2

// Define the sensor types
#define SENSOR_TYPE_TEMPERATURE 0
#define SENSOR_TYPE_HUMIDITY 1
#define SENSOR_TYPE_MOTION 2

// Define the actuator types
#define ACTUATOR_TYPE_LIGHT 0
#define ACTUATOR_TYPE_FAN 1

// Define the data structure for a sensor
typedef struct {
    int type;
    float value;
} sensor_t;

// Define the data structure for an actuator
typedef struct {
    int type;
    bool state;
} actuator_t;

// Define the data structure for the smart home
typedef struct {
    sensor_t sensors[NUM_SENSORS];
    actuator_t actuators[NUM_ACTUATORS];
} smart_home_t;

// Function to initialize the smart home
void smart_home_init(smart_home_t *smart_home) {
    // Initialize the sensors
    for (int i = 0; i < NUM_SENSORS; i++) {
        smart_home->sensors[i].type = i;
        smart_home->sensors[i].value = 0.0f;
    }

    // Initialize the actuators
    for (int i = 0; i < NUM_ACTUATORS; i++) {
        smart_home->actuators[i].type = i;
        smart_home->actuators[i].state = false;
    }
}

// Function to update the sensor values
void smart_home_update_sensors(smart_home_t *smart_home) {
    // Generate random sensor values
    for (int i = 0; i < NUM_SENSORS; i++) {
        switch (smart_home->sensors[i].type) {
            case SENSOR_TYPE_TEMPERATURE:
                smart_home->sensors[i].value = (float)rand() / (float)RAND_MAX * 100.0f;
                break;
            case SENSOR_TYPE_HUMIDITY:
                smart_home->sensors[i].value = (float)rand() / (float)RAND_MAX * 100.0f;
                break;
            case SENSOR_TYPE_MOTION:
                smart_home->sensors[i].value = (float)rand() / (float)RAND_MAX;
                break;
        }
    }
}

// Function to update the actuator states
void smart_home_update_actuators(smart_home_t *smart_home) {
    // Update the light actuator based on the temperature sensor
    if (smart_home->sensors[SENSOR_TYPE_TEMPERATURE].value > 75.0f) {
        smart_home->actuators[ACTUATOR_TYPE_LIGHT].state = true;
    } else {
        smart_home->actuators[ACTUATOR_TYPE_LIGHT].state = false;
    }

    // Update the fan actuator based on the humidity sensor
    if (smart_home->sensors[SENSOR_TYPE_HUMIDITY].value > 60.0f) {
        smart_home->actuators[ACTUATOR_TYPE_FAN].state = true;
    } else {
        smart_home->actuators[ACTUATOR_TYPE_FAN].state = false;
    }
}

// Function to print the smart home state
void smart_home_print_state(smart_home_t *smart_home) {
    // Print the sensor values
    printf("Sensors:\n");
    for (int i = 0; i < NUM_SENSORS; i++) {
        switch (smart_home->sensors[i].type) {
            case SENSOR_TYPE_TEMPERATURE:
                printf("  Temperature: %.2f degrees Celsius\n", smart_home->sensors[i].value);
                break;
            case SENSOR_TYPE_HUMIDITY:
                printf("  Humidity: %.2f percent\n", smart_home->sensors[i].value);
                break;
            case SENSOR_TYPE_MOTION:
                printf("  Motion: %.2f\n", smart_home->sensors[i].value);
                break;
        }
    }

    // Print the actuator states
    printf("Actuators:\n");
    for (int i = 0; i < NUM_ACTUATORS; i++) {
        switch (smart_home->actuators[i].type) {
            case ACTUATOR_TYPE_LIGHT:
                printf("  Light: %s\n", smart_home->actuators[i].state ? "On" : "Off");
                break;
            case ACTUATOR_TYPE_FAN:
                printf("  Fan: %s\n", smart_home->actuators[i].state ? "On" : "Off");
                break;
        }
    }
}

// Main function
int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Create a smart home
    smart_home_t smart_home;

    // Initialize the smart home
    smart_home_init(&smart_home);

    // Update the sensor values
    smart_home_update_sensors(&smart_home);

    // Update the actuator states
    smart_home_update_actuators(&smart_home);

    // Print the smart home state
    smart_home_print_state(&smart_home);

    return 0;
}