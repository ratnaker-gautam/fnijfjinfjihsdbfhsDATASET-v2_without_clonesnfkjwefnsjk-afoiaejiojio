//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_SENSORS 10
#define TEMP_LOG_FILE "temperature_log.txt"
#define TEMP_THRESHOLD 30.0

typedef struct {
    char sensor_id[20];
    float current_temp;
    int alert_triggered;
} TemperatureSensor;

void initialize_sensors(TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        snprintf(sensors[i].sensor_id, sizeof(sensors[i].sensor_id), "Sensor_%d", i + 1);
        sensors[i].current_temp = 0.0;
        sensors[i].alert_triggered = 0;
    }
}

void read_temperature(TemperatureSensor* sensor) {
    // Simulating temperature readings. In real scenario, this would read from a sensor.
    sensor->current_temp = (float)(rand() % 100); // Random temperature between 0 and 99.
}

void log_temperature(TemperatureSensor* sensor) {
    FILE* log_file = fopen(TEMP_LOG_FILE, "a");
    if (log_file != NULL) {
        fprintf(log_file, "ID: %s, Temperature: %.2f\n", sensor->sensor_id, sensor->current_temp);
        fclose(log_file);
    } else {
        perror("Error opening log file");
    }
}

void monitor_temperature(TemperatureSensor* sensor) {
    if (sensor->current_temp > TEMP_THRESHOLD && !sensor->alert_triggered) {
        printf("Alert! %s has exceeded the threshold. Current Temp: %.2f\n", sensor->sensor_id, sensor->current_temp);
        sensor->alert_triggered = 1;
    } else if (sensor->current_temp <= TEMP_THRESHOLD) {
        sensor->alert_triggered = 0; // Reset alert if temperature is normal again.
    }
}

void display_sensor_info(TemperatureSensor* sensor) {
    printf("Sensor ID: %s, Current Temperature: %.2f, Alert: %s\n", 
            sensor->sensor_id, 
            sensor->current_temp, 
            sensor->alert_triggered ? "Triggered" : "Normal");
}

void run_temperature_monitoring(TemperatureSensor sensors[], int count) {
    while (1) {
        for (int i = 0; i < count; i++) {
            read_temperature(&sensors[i]);
            log_temperature(&sensors[i]);
            monitor_temperature(&sensors[i]);
            display_sensor_info(&sensors[i]);
        }
        sleep(5); // Pause for 5 seconds before the next reading.
    }
}

int main() {
    TemperatureSensor sensors[MAX_SENSORS];
    int sensor_count = 5; // Set number of sensors to monitor

    srand(time(NULL)); // Seed for random number generation
    initialize_sensors(sensors, sensor_count);
    printf("Starting temperature monitoring for %d sensors...\n", sensor_count);
    run_temperature_monitoring(sensors, sensor_count);

    return 0;
}