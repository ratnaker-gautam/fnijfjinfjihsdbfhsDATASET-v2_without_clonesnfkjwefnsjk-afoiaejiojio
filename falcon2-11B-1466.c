//Falcon2-11B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_ALIENS 100
#define MAX_ALIEN_SENSORS 100

typedef struct {
    int x;
    int y;
    int sensor_state;
} Alien;

typedef struct {
    int x;
    int y;
    int sensor_state;
} AlienSensor;

int main() {
    srand(time(NULL));

    Alien aliens[MAX_ALIENS];
    AlienSensor sensors[MAX_ALIEN_SENSORS];

    // Initialize the aliens
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 100;
        aliens[i].y = rand() % 100;
        aliens[i].sensor_state = rand() % 2;
    }

    // Initialize the sensors
    for (int i = 0; i < MAX_ALIEN_SENSORS; i++) {
        sensors[i].x = rand() % 100;
        sensors[i].y = rand() % 100;
        sensors[i].sensor_state = rand() % 2;
    }

    // Print the initial state of the aliens and sensors
    printf("Initial state of aliens:\n");
    for (int i = 0; i < MAX_ALIENS; i++) {
        printf("x: %d, y: %d, sensor_state: %d\n", aliens[i].x, aliens[i].y, aliens[i].sensor_state);
    }

    printf("Initial state of sensors:\n");
    for (int i = 0; i < MAX_ALIEN_SENSORS; i++) {
        printf("x: %d, y: %d, sensor_state: %d\n", sensors[i].x, sensors[i].y, sensors[i].sensor_state);
    }

    // Perform the alien invasion simulation
    for (int i = 0; i < 100; i++) {
        // Update the sensor states
        for (int j = 0; j < MAX_ALIEN_SENSORS; j++) {
            sensors[j].sensor_state = 0;
        }

        for (int k = 0; k < MAX_ALIENS; k++) {
            for (int l = 0; l < MAX_ALIEN_SENSORS; l++) {
                if (aliens[k].x == sensors[l].x && aliens[k].y == sensors[l].y) {
                    sensors[l].sensor_state = 1;
                }
            }
        }

        // Update the alien states
        for (int m = 0; m < MAX_ALIENS; m++) {
            if (aliens[m].sensor_state == 0) {
                aliens[m].sensor_state = rand() % 2;
            }
        }

        // Print the updated state of the aliens and sensors
        printf("Iteration %d:\n", i + 1);
        printf("State of aliens:\n");
        for (int n = 0; n < MAX_ALIENS; n++) {
            printf("x: %d, y: %d, sensor_state: %d\n", aliens[n].x, aliens[n].y, aliens[n].sensor_state);
        }

        printf("State of sensors:\n");
        for (int o = 0; o < MAX_ALIEN_SENSORS; o++) {
            printf("x: %d, y: %d, sensor_state: %d\n", sensors[o].x, sensors[o].y, sensors[o].sensor_state);
        }
    }

    return 0;
}