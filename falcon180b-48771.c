//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SENSORS 10
#define FREQUENCY 1000 // in milliseconds

// data structure for each sensor
typedef struct {
    char name[20];
    float temperature;
    float threshold;
} sensor_t;

sensor_t sensors[NUM_SENSORS];

// function to read sensor data
void read_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].temperature = rand() % 50 + 20; // simulate random temperature data
        if (sensors[i].temperature > sensors[i].threshold) {
            printf("ALERT: Sensor %s temperature is above threshold (%d > %d)\n", sensors[i].name, (int)sensors[i].temperature, (int)sensors[i].threshold);
        }
    }
}

// function to display sensor data
void display_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        printf("Sensor %s: %.2f C\n", sensors[i].name, sensors[i].temperature);
    }
}

int main() {
    // initialize sensor data
    for (int i = 0; i < NUM_SENSORS; i++) {
        sprintf(sensors[i].name, "Sensor %d", i+1);
        sensors[i].temperature = 0;
        sensors[i].threshold = 25; // set default threshold
    }

    // main loop
    while (1) {
        read_sensors();
        display_sensors();
        sleep(FREQUENCY);
    }

    return 0;
}