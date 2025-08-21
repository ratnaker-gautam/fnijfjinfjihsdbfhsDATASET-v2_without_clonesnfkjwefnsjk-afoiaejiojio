//Falcon-180B DATASET v1.0 Category: Smart home automation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <string.h>

#define NUM_SENSORS 3
#define NUM_ACTUATORS 4
#define SENSOR_THRESHOLD 100
#define ACTUATOR_DELAY 500

typedef struct {
    int value;
    bool active;
} sensor_t;

typedef struct {
    char name[20];
    bool active;
} actuator_t;

sensor_t sensors[NUM_SENSORS];
actuator_t actuators[NUM_ACTUATORS];

void init_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].value = 0;
        sensors[i].active = false;
    }
}

void init_actuators() {
    for (int i = 0; i < NUM_ACTUATORS; i++) {
        actuators[i].active = false;
    }
}

void read_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].value = rand() % 100;
        if (sensors[i].value > SENSOR_THRESHOLD) {
            sensors[i].active = true;
        } else {
            sensors[i].active = false;
        }
    }
}

void activate_actuators() {
    for (int i = 0; i < NUM_ACTUATORS; i++) {
        if (actuators[i].active) {
            printf("Activating actuator %s...\n", actuators[i].name);
            sleep(ACTUATOR_DELAY);
        }
    }
}

int main() {
    init_sensors();
    init_actuators();

    while (true) {
        read_sensors();
        activate_actuators();
        sleep(2);
    }

    return 0;
}