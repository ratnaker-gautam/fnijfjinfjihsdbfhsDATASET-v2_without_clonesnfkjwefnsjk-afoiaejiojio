//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_SENSORS 10
#define MAX_DATA_POINTS 1000

typedef struct {
    char name[20];
    float temperature;
    time_t timestamp;
} SensorData;

SensorData sensors[MAX_SENSORS];

void read_sensors() {
    // Read temperature data from sensors and store in global sensors array
}

void print_sensor_data(int sensor_index) {
    printf("Sensor %s:\n", sensors[sensor_index].name);
    printf("Current temperature: %.2f C\n", sensors[sensor_index].temperature);
    printf("Last updated: %s\n", ctime(&sensors[sensor_index].timestamp));
}

void main() {
    int num_sensors = 0;

    // Initialize sensors array with default values
    for (int i = 0; i < MAX_SENSORS; i++) {
        strcpy(sensors[i].name, "Sensor X");
        sensors[i].temperature = 0;
        sensors[i].timestamp = 0;
    }

    // Read sensor data from user input
    char sensor_name[20];
    float temperature;
    time_t timestamp;

    while (1) {
        printf("Enter sensor name (or 'quit' to exit): ");
        scanf("%s", sensor_name);

        if (strcmp(sensor_name, "quit") == 0) {
            break;
        }

        printf("Enter temperature: ");
        scanf("%f", &temperature);

        gettimeofday(&timestamp, NULL);

        for (int i = 0; i < MAX_SENSORS; i++) {
            if (strcmp(sensors[i].name, sensor_name) == 0) {
                sensors[i].temperature = temperature;
                sensors[i].timestamp = timestamp;
                break;
            }
        }

        if (num_sensors >= MAX_SENSORS) {
            printf("Maximum number of sensors reached.\n");
        } else {
            strcpy(sensors[num_sensors].name, sensor_name);
            sensors[num_sensors].temperature = temperature;
            sensors[num_sensors].timestamp = timestamp;
            num_sensors++;
        }
    }

    // Print sensor data
    for (int i = 0; i < num_sensors; i++) {
        print_sensor_data(i);
    }

    return 0;
}