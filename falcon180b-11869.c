//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SENSORS 5
#define NUM_ACTUATORS 4
#define SENSOR_LOW_THRESHOLD 20
#define SENSOR_HIGH_THRESHOLD 30
#define ACTUATOR_ON_VALUE 1
#define ACTUATOR_OFF_VALUE 0

typedef struct {
    int value;
    int threshold_low;
    int threshold_high;
} Sensor;

typedef struct {
    int value;
} Actuator;

Sensor sensors[NUM_SENSORS];
Actuator actuators[NUM_ACTUATORS];

void initialize_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].value = rand() % 100;
        sensors[i].threshold_low = SENSOR_LOW_THRESHOLD;
        sensors[i].threshold_high = SENSOR_HIGH_THRESHOLD;
    }
}

void initialize_actuators() {
    for (int i = 0; i < NUM_ACTUATORS; i++) {
        actuators[i].value = ACTUATOR_OFF_VALUE;
    }
}

void update_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].value = rand() % 100;
        if (sensors[i].value < sensors[i].threshold_low) {
            printf("Sensor %d value is low: %d\n", i, sensors[i].value);
        } else if (sensors[i].value > sensors[i].threshold_high) {
            printf("Sensor %d value is high: %d\n", i, sensors[i].value);
        }
    }
}

void control_actuators() {
    for (int i = 0; i < NUM_ACTUATORS; i++) {
        if (actuators[i].value == ACTUATOR_OFF_VALUE) {
            if (rand() % 2 == 0) {
                printf("Turning on actuator %d\n", i);
                actuators[i].value = ACTUATOR_ON_VALUE;
            }
        } else {
            if (rand() % 2 == 0) {
                printf("Turning off actuator %d\n", i);
                actuators[i].value = ACTUATOR_OFF_VALUE;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    initialize_sensors();
    initialize_actuators();

    while (1) {
        update_sensors();
        control_actuators();
        sleep(1);
    }

    return 0;
}