//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 5
#define THRESHOLD_HIGH 75.0
#define THRESHOLD_LOW 65.0

typedef struct {
    int id;
    float temperature;
    char state[20]; // to hold status messages
} Sensor;

void init_sensor(Sensor *sensor, int id) {
    sensor->id = id;
    sensor->temperature = ((float)rand() / RAND_MAX) * 50 + 50; // Simulates a temperature between 50°F - 100°F
    strncpy(sensor->state, "OK", sizeof(sensor->state));
}

void update_temperature(Sensor *sensor) {
    // Randomly change the temperature for simulation purposes
    sensor->temperature += ((float)rand() / RAND_MAX * 4 - 2); // Change by -2 to +2 degrees
    if (sensor->temperature > THRESHOLD_HIGH) {
        strncpy(sensor->state, "High Temp ALERT!", sizeof(sensor->state));
    } else if (sensor->temperature < THRESHOLD_LOW) {
        strncpy(sensor->state, "Low Temp ALERT!", sizeof(sensor->state));
    } else {
        strncpy(sensor->state, "OK", sizeof(sensor->state));
    }
}

void display_readings(Sensor sensors[], int count) {
    printf("\n--- Temperature Readings ---\n");
    for (int i = 0; i < count; i++) {
        printf("Sensor ID: %d, Temperature: %.2f °F, Status: %s\n", 
            sensors[i].id, sensors[i].temperature, sensors[i].state);
    }
    printf("----------------------------\n");
}

void log_to_file(Sensor sensors[], int count) {
    FILE *file = fopen("temperature_log.txt", "a");
    if (file) {
        time_t now = time(NULL);
        fprintf(file, "\n--- Log Entry at %s ---\n", ctime(&now));
        for (int i = 0; i < count; i++) {
            fprintf(file, "Sensor ID: %d, Temperature: %.2f °F, Status: %s\n", 
                sensors[i].id, sensors[i].temperature, sensors[i].state);
        }
        fprintf(file, "----------------------------\n");
        fclose(file);
    } else {
        perror("Could not open log file");
    }
}

int main() {
    Sensor sensors[MAX_SENSORS];
    int i;
    srand(time(NULL)); // Seed for random number generation
    
    // Initialize sensors
    for (i = 0; i < MAX_SENSORS; i++) {
        init_sensor(&sensors[i], i + 1);
    }
    
    // Monitor temperatures
    while (1) {
        update_temperature(sensors);
        display_readings(sensors, MAX_SENSORS);
        log_to_file(sensors, MAX_SENSORS);
        sleep(5); // Wait for 5 seconds before the next reading
    }
    
    return 0;
}