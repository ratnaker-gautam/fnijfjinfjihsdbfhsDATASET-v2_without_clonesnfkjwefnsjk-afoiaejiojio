//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 5
#define TEMP_THRESHOLD_HIGH 30
#define TEMP_THRESHOLD_LOW 10

typedef struct {
    int id;
    float temperature;
} Sensor;

void initialize_sensors(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0.0;
    }
}

float read_temperature() {
    // Simulate a temperature read; in real scenarios, this would read from an actual sensor
    return (float)(rand() % 50); // Random temperature between 0 and 49 degrees
}

void update_sensor_data(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].temperature = read_temperature();
    }
}

void display_temperatures(Sensor sensors[], int count) {
    printf("Sensor ID\tTemperature (°C)\n");
    printf("--------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t\t%.2f\n", sensors[i].id, sensors[i].temperature);
    }
    printf("--------------------------------\n");
}

void check_temperature_alerts(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        if (sensors[i].temperature > TEMP_THRESHOLD_HIGH) {
            printf("Alert! Sensor %d: High temperature detected (%.2f°C)!\n", 
                   sensors[i].id, sensors[i].temperature);
        } else if (sensors[i].temperature < TEMP_THRESHOLD_LOW) {
            printf("Alert! Sensor %d: Low temperature detected (%.2f°C)!\n", 
                   sensors[i].id, sensors[i].temperature);
        }
    }
}

void monitor_temperature(Sensor sensors[], int count) {
    while (1) {
        update_sensor_data(sensors, count);
        display_temperatures(sensors, count);
        check_temperature_alerts(sensors, count);
        
        printf("Monitoring... Press Ctrl+C to exit.\n");
        sleep(5); // Wait for 5 seconds before the next update
    }
}

int main() {
    srand(time(NULL)); // Initialize random number generator
    Sensor sensors[MAX_SENSORS];

    initialize_sensors(sensors, MAX_SENSORS);
    printf("Temperature Monitor Initialized with %d Sensors\n", MAX_SENSORS);
    
    monitor_temperature(sensors, MAX_SENSORS);
    
    return 0;
}