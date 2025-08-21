//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENSORS 5
#define NUM_READINGS 10
#define TEMP_RANGE_LOW 15.0
#define TEMP_RANGE_HIGH 30.0

typedef struct {
    int id;
    float current_temp;
} TemperatureSensor;

void initialize_sensors(TemperatureSensor* sensors, int num_sensors) {
    for (int i = 0; i < num_sensors; i++) {
        sensors[i].id = i + 1;
        sensors[i].current_temp = TEMP_RANGE_LOW + (rand() % (int)(TEMP_RANGE_HIGH - TEMP_RANGE_LOW + 1));
    }
}

float read_sensor_temperature() {
    return TEMP_RANGE_LOW + (rand() % (int)(TEMP_RANGE_HIGH - TEMP_RANGE_LOW + 1)) + (rand() % 100) / 100.0;
}

void display_temperature(TemperatureSensor* sensors, int num_sensors) {
    printf("Sensor ID\tCurrent Temperature (°C)\n");
    printf("======================================\n");
    for (int i = 0; i < num_sensors; i++) {
        printf("%d\t\t%.2f\n", sensors[i].id, sensors[i].current_temp);
    }
    printf("======================================\n");
}

void monitor_temperatures(TemperatureSensor* sensors, int num_sensors, int num_readings) {
    for (int reading = 0; reading < num_readings; reading++) {
        printf("Reading %d:\n", reading + 1);
        for (int i = 0; i < num_sensors; i++) {
            sensors[i].current_temp = read_sensor_temperature();
        }
        display_temperature(sensors, num_sensors);
        sleep(1); // Wait for 1 second before the next reading
    }
}

void alert_high_temperature(TemperatureSensor* sensors, int num_sensors) {
    printf("Checking for high temperatures...\n");
    for (int i = 0; i < num_sensors; i++) {
        if (sensors[i].current_temp > 25.0) {
            printf("Alert! Sensor %d has exceeded the safe temperature: %.2f°C\n", sensors[i].id, sensors[i].current_temp);
        }
    }
}

int main() {
    srand(time(0));
    
    TemperatureSensor sensors[MAX_SENSORS];
    initialize_sensors(sensors, MAX_SENSORS);
    
    printf("Temperature Monitoring System\n");
    printf("==============================\n");
    
    monitor_temperatures(sensors, MAX_SENSORS, NUM_READINGS);
    alert_high_temperature(sensors, MAX_SENSORS);
    
    return 0;
}