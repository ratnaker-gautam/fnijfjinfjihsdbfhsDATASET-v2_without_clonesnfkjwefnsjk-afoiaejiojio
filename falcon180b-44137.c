//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SENSORS 10
#define SENSOR_ID_LENGTH 10

// Structure to hold sensor information
typedef struct {
    char id[SENSOR_ID_LENGTH];
    double temperature;
    time_t last_update;
} Sensor;

// Function to initialize a sensor
void init_sensor(Sensor* sensor, char* id) {
    strcpy(sensor->id, id);
    sensor->temperature = 0.0;
    sensor->last_update = 0;
}

// Function to update a sensor's temperature
void update_sensor(Sensor* sensor, double temp) {
    sensor->temperature = temp;
    sensor->last_update = time(NULL);
}

// Function to print all sensors' information
void print_sensors(Sensor sensors[], int num_sensors) {
    printf("ID\tTemperature\tLast Update\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%s\t%.2f\t%s\n", sensors[i].id, sensors[i].temperature, ctime(&sensors[i].last_update));
    }
}

int main() {
    // Initialize sensors
    Sensor sensors[MAX_SENSORS];
    int num_sensors = 0;
    init_sensor(&sensors[num_sensors], "CPU");
    num_sensors++;
    init_sensor(&sensors[num_sensors], "GPU");
    num_sensors++;

    // Main loop
    while (1) {
        // Update temperatures
        update_sensor(&sensors[0], 50.0);
        update_sensor(&sensors[1], 60.0);

        // Print sensors' information
        print_sensors(sensors, num_sensors);

        // Wait for 5 seconds
        sleep(5);
    }

    return 0;
}