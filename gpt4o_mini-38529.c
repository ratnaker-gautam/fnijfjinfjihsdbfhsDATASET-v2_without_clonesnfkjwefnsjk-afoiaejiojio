//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENSORS 10
#define TEMP_LIMIT 75.0
#define TEMP_UPDATE_INTERVAL 5 // in seconds

typedef struct {
    int id;
    float current_temp;
    float avg_temp;
    int temp_readings_count;
} Sensor;

void initialize_sensor(Sensor *sensor, int id) {
    sensor->id = id;
    sensor->current_temp = 0.0;
    sensor->avg_temp = 0.0;
    sensor->temp_readings_count = 0;
}

void update_sensor_temperature(Sensor *sensor) {
    // Simulate reading a temperature for the sensor
    sensor->current_temp = (rand() % 100) + (rand() % 100) / 100.0; // Random temp between 0 and 100
    sensor->avg_temp = ((sensor->avg_temp * sensor->temp_readings_count) + sensor->current_temp) / (++sensor->temp_readings_count);
}

void display_sensor_data(Sensor *sensor) {
    printf("Sensor ID: %d\n", sensor->id);
    printf("Current Temperature: %.2f °C\n", sensor->current_temp);
    printf("Average Temperature: %.2f °C\n", sensor->avg_temp);
    if(sensor->current_temp > TEMP_LIMIT) {
        printf("Warning: Current temperature exceeds limit!\n");
    }
    printf("-----------------------------\n");
}

void read_sensor_data(Sensor sensors[], int sensor_count) {
    for (int i = 0; i < sensor_count; i++) {
        update_sensor_temperature(&sensors[i]);
        display_sensor_data(&sensors[i]);
    }
}

void simulate_monitoring(Sensor sensors[], int sensor_count) {
    while (1) {
        printf("Reading sensor data...\n");
        read_sensor_data(sensors, sensor_count);
        sleep(TEMP_UPDATE_INTERVAL);
    }
}

int main() {
    srand(time(NULL)); // Seed for random number generation
    Sensor sensors[MAX_SENSORS];

    // Initialize sensors
    for (int i = 0; i < MAX_SENSORS; i++) {
        initialize_sensor(&sensors[i], i + 1);
    }

    printf("Starting temperature monitor...\n");
    simulate_monitoring(sensors, MAX_SENSORS);

    return 0;
}