//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SENSORS 3
#define SENSOR_INTERVAL 5 // seconds
#define THRESHOLD_HIGH 30 // degrees Celsius
#define THRESHOLD_LOW 20 // degrees Celsius

typedef struct {
    char name[20];
    int id;
    float temperature;
    time_t last_updated;
} Sensor;

Sensor sensors[NUM_SENSORS];

void init_sensors() {
    for (int i = 0; i < NUM_SENSORS; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0;
        sensors[i].last_updated = 0;
    }
}

void update_sensor_temperature(int sensor_id, float temperature) {
    sensors[sensor_id - 1].temperature = temperature;
    sensors[sensor_id - 1].last_updated = time(NULL);
}

void print_sensor_data() {
    printf("Sensor ID | Sensor Name | Temperature (C) | Last Updated\n");
    printf("-------------------------------------------------------------\n");
    for (int i = 0; i < NUM_SENSORS; i++) {
        printf("%d | %s | %.2f | %s\n", sensors[i].id, sensors[i].name, sensors[i].temperature, ctime(&sensors[i].last_updated));
    }
}

int main() {
    init_sensors();

    while (1) {
        for (int i = 0; i < NUM_SENSORS; i++) {
            float temperature = rand() % 41 + 20; // generate random temperature between 20 and 60 degrees Celsius
            update_sensor_temperature(i + 1, temperature);

            if (temperature > THRESHOLD_HIGH || temperature < THRESHOLD_LOW) {
                printf("Alert: Sensor %d temperature is out of range (%.2f C)\n", i + 1, temperature);
            }
        }

        print_sensor_data();

        sleep(SENSOR_INTERVAL);
    }

    return 0;
}