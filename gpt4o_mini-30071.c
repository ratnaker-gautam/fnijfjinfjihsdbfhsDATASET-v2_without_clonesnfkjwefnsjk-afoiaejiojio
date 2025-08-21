//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 10
#define TEMP_THRESHOLD 75.0

typedef struct {
    int id;
    float temperature;
    time_t last_checked;
} Sensor;

void initialize_sensors(Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0.0;
        sensors[i].last_checked = time(NULL);
    }
}

void update_sensor_temperature(Sensor *sensor) {
    // Simulate reading from a temperature sensor
    sensor->temperature = (rand() % 100) / 1.0; // Random temperature between 0 and 99
    sensor->last_checked = time(NULL);
}

void display_sensor_data(const Sensor sensors[], int count) {
    printf("\nTemperature Monitor Report:\n");
    printf("--------------------------------------\n");
    printf("ID\tTemperature (°F)\tLast Checked\n");
    printf("--------------------------------------\n");
    
    for (int i = 0; i < count; i++) {
        printf("%d\t%.2f\t\t%s", sensors[i].id, sensors[i].temperature, ctime(&(sensors[i].last_checked)));
    }
    printf("--------------------------------------\n");
}

void check_temperature_alerts(const Sensor sensors[], int count) {
    for (int i = 0; i < count; i++) {
        if (sensors[i].temperature > TEMP_THRESHOLD) {
            printf("ALERT: Sensor ID %d has detected a high temperature of %.2f°F\n", sensors[i].id, sensors[i].temperature);
        }
    }
}

int main() {
    srand(time(0)); // Seed random number generator
    Sensor sensors[MAX_SENSORS];
    initialize_sensors(sensors, MAX_SENSORS);

    while (1) {
        for (int i = 0; i < MAX_SENSORS; i++) {
            update_sensor_temperature(&sensors[i]);
        }

        display_sensor_data(sensors, MAX_SENSORS);
        check_temperature_alerts(sensors, MAX_SENSORS);
        
        sleep(5); // Wait for 5 seconds before the next reading
    }

    return 0;
}