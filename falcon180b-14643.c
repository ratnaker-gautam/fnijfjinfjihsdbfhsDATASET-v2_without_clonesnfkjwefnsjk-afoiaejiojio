//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of temperature sensors
#define NUM_SENSORS 5

// Define the structure for a temperature sensor
typedef struct {
    char name[20];
    int reading;
} Sensor;

// Define the array of temperature sensors
Sensor sensors[NUM_SENSORS];

// Define the function prototypes
void init_sensors(void);
void read_sensors(void);
void print_sensors(void);
void main_loop(void);

int main(void) {
    init_sensors();
    main_loop();
    return 0;
}

// Initialize the temperature sensors
void init_sensors(void) {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].reading = 0;
        sprintf(sensors[i].name, "Sensor %d", i + 1);
    }
}

// Read the temperature sensors
void read_sensors(void) {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].reading = rand() % 100;
    }
}

// Print the temperature sensors
void print_sensors(void) {
    for (int i = 0; i < NUM_SENSORS; i++) {
        printf("Sensor %s: %d degrees\n", sensors[i].name, sensors[i].reading);
    }
}

// The main program loop
void main_loop(void) {
    while (1) {
        print_sensors();
        sleep(5);
    }
}