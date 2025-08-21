//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define MAX_SENSORS 5
#define THRESHOLD_HIGH 80
#define THRESHOLD_LOW 20

typedef struct {
    int id;
    float temperature;
} TemperatureSensor;

void initialize_sensors(TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = (rand() % 100);  // Generate a random temperature between 0 and 99
    }
}

void display_sensor_data(const TemperatureSensor sensors[], int count) {
    printf("Sensor ID\tTemperature (°C)\n");
    printf("-----------------------------------\n");
    for (int i = 0; i < count; i++) {
        printf("%d\t\t%.2f\n", sensors[i].id, sensors[i].temperature);
    }
}

void check_for_alerts(const TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        if (sensors[i].temperature > THRESHOLD_HIGH) {
            printf("ALERT: Sensor %d has HIGH temperature: %.2f°C\n", sensors[i].id, sensors[i].temperature);
        } else if (sensors[i].temperature < THRESHOLD_LOW) {
            printf("ALERT: Sensor %d has LOW temperature: %.2f°C\n", sensors[i].id, sensors[i].temperature);
        }
    }
}

void simulate_temperature_readings(TemperatureSensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        // Vary the temperature slightly with a random offset
        float offset = (rand() % 201 - 100) / 10.0; // Random float between -10.0 and +10.0
        sensors[i].temperature += offset;

        // Keep the temperature within bounds
        if (sensors[i].temperature < 0) {
            sensors[i].temperature = 0;
        } else if (sensors[i].temperature > 100) {
            sensors[i].temperature = 100;
        }
    }
}

int main() {
    TemperatureSensor sensors[MAX_SENSORS];

    srand(time(NULL));
    initialize_sensors(sensors, MAX_SENSORS);

    while (1) {
        simulate_temperature_readings(sensors, MAX_SENSORS);
        display_sensor_data(sensors, MAX_SENSORS);
        check_for_alerts(sensors, MAX_SENSORS);
        
        printf("Waiting for next readings...\n");
        sleep(2);  // Wait for 2 seconds before next reading
        printf("\n");
    }

    return 0;
}