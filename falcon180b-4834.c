//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SENSORS 4
#define SENSOR_INTERVAL 5 // seconds

// Struct to hold sensor data
typedef struct {
    double temperature;
    time_t timestamp;
} SensorData;

// Function to read temperature from a sensor
double read_sensor(int sensor_num) {
    double temperature = 0;
    // Code to read temperature from sensor goes here
    return temperature;
}

// Function to format temperature as a string
char* format_temperature(double temperature) {
    char* formatted_temp = malloc(20 * sizeof(char));
    sprintf(formatted_temp, "%.2f", temperature);
    return formatted_temp;
}

// Function to log sensor data
void log_sensor_data(SensorData* data) {
    FILE* log_file = fopen("sensor_data.log", "a");
    if (log_file!= NULL) {
        fprintf(log_file, "%.2f, %s\n", data->temperature, asctime(localtime(&data->timestamp)));
        fclose(log_file);
    }
}

// Function to print sensor data to console
void print_sensor_data(SensorData* data) {
    printf("%.2f @ %s\n", data->temperature, asctime(localtime(&data->timestamp)));
}

int main() {
    SensorData sensors[NUM_SENSORS];
    int i;

    // Initialize sensor data
    for (i = 0; i < NUM_SENSORS; i++) {
        sensors[i].temperature = 0;
        sensors[i].timestamp = time(NULL);
    }

    // Main loop
    while (1) {
        // Read temperature from each sensor and update sensor data
        for (i = 0; i < NUM_SENSORS; i++) {
            sensors[i].temperature = read_sensor(i);
            sensors[i].timestamp = time(NULL);
        }

        // Log sensor data to file
        for (i = 0; i < NUM_SENSORS; i++) {
            log_sensor_data(&sensors[i]);
        }

        // Print sensor data to console
        for (i = 0; i < NUM_SENSORS; i++) {
            print_sensor_data(&sensors[i]);
        }

        // Wait for SENSOR_INTERVAL seconds before reading again
        sleep(SENSOR_INTERVAL);
    }

    return 0;
}