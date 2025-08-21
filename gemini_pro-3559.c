//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include <time.h>
#include <unistd.h>
#include <sys/time.h>

// Sensor data structure
typedef struct {
    char name[32];
    int16_t temperature;
    struct timeval timestamp;
} sensor_data_t;

// Sensor array
#define NUM_SENSORS 5
sensor_data_t sensors[NUM_SENSORS];

// Function to read sensor data
int read_sensor_data(void)
{
    // Simulate sensor data
    for (int i = 0; i < NUM_SENSORS; i++) {
        sprintf(sensors[i].name, "Sensor %d", i + 1);
        sensors[i].temperature = rand() % 100;
        gettimeofday(&sensors[i].timestamp, NULL);
    }

    return 0;
}

// Function to print sensor data
void print_sensor_data(void)
{
    printf("Sensor data:\n");
    for (int i = 0; i < NUM_SENSORS; i++) {
        printf("%s: %d°C\n", sensors[i].name, sensors[i].temperature);
    }
}

// Function to log sensor data to a file
int log_sensor_data(void)
{
    FILE *fp;

    // Open the log file
    fp = fopen("sensor_data.log", "a");
    if (fp == NULL) {
        perror("fopen");
        return -1;
    }

    // Write the sensor data to the file
    for (int i = 0; i < NUM_SENSORS; i++) {
        fprintf(fp, "%s, %d, %ld.%06ld\n", sensors[i].name, sensors[i].temperature, sensors[i].timestamp.tv_sec, sensors[i].timestamp.tv_usec);
    }

    // Close the log file
    fclose(fp);

    return 0;
}

// Main function
int main(void)
{
    // Initialize the random number generator
    srand(time(NULL));

    // Read sensor data
    read_sensor_data();

    // Print sensor data
    print_sensor_data();

    // Log sensor data
    log_sensor_data();

    return 0;
}