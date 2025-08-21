//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_TEMP_SENSORS 4
#define TEMP_SENSOR_NAME_LENGTH 16

typedef struct {
    char name[TEMP_SENSOR_NAME_LENGTH];
    double temperature;
    double threshold;
} TemperatureSensor;

void initialize_temperature_sensors(TemperatureSensor* sensors, int num_sensors) {
    for (int i = 0; i < num_sensors; i++) {
        sensors[i].temperature = 0;
        sensors[i].threshold = 0;
        memset(sensors[i].name, 0, TEMP_SENSOR_NAME_LENGTH);
    }
}

int read_temperature_sensor(TemperatureSensor* sensor) {
    return 0;
}

void set_temperature_threshold(TemperatureSensor* sensor, double threshold) {
    sensor->threshold = threshold;
}

void print_temperature_sensors(TemperatureSensor* sensors, int num_sensors) {
    for (int i = 0; i < num_sensors; i++) {
        printf("Sensor %d: %s, Temperature: %.2f°C, Threshold: %.2f°C\n", i+1, sensors[i].name, sensors[i].temperature, sensors[i].threshold);
    }
}

int main() {
    TemperatureSensor sensors[MAX_TEMP_SENSORS];
    initialize_temperature_sensors(sensors, MAX_TEMP_SENSORS);
    
    while(1) {
        time_t now = time(0);
        struct tm* current_time = localtime(&now);
        printf("Current time: %s\n", asctime(current_time));
        
        for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
            read_temperature_sensor(&sensors[i]);
        }
        
        for (int i = 0; i < MAX_TEMP_SENSORS; i++) {
            if (sensors[i].temperature > sensors[i].threshold) {
                printf("Temperature alert for sensor %d: %.2f°C > %.2f°C\n", i+1, sensors[i].temperature, sensors[i].threshold);
            }
        }
        
        printf("\n");
        sleep(10);
    }
    
    return 0;
}