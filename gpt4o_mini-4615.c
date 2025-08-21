//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_SENSORS 5
#define TEMP_THRESHOLD 75.0
#define SENSOR_READING_INTERVAL 2 // seconds

typedef struct {
    int id;
    float temperature;
    time_t last_reading_time;
} Sensor;

void initialize_sensors(Sensor sensors[], int size) {
    for (int i = 0; i < size; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0.0;
        sensors[i].last_reading_time = 0;
    }
}

void simulate_sensor_reading(Sensor *sensor) {
    // Simulating temperature variation
    sensor->temperature = 60.0 + (rand() % 40); // Random value between 60 to 100
    sensor->last_reading_time = time(NULL);  // Update the last reading time
}

void log_temperature(Sensor sensors[], int size) {
    FILE *log_file = fopen("temperature_log.txt", "a");
    if (log_file == NULL) {
        perror("Failed to open log file");
        exit(EXIT_FAILURE);
    }

    for (int i = 0; i < size; i++) {
        fprintf(log_file, "Sensor %d: Temperature = %.2f °F, Last Reading Time = %s",
                sensors[i].id, sensors[i].temperature, ctime(&(sensors[i].last_reading_time)));
    }

    fclose(log_file);
}

void check_temperature(Sensor sensors[], int size) {
    for (int i = 0; i < size; i++) {
        if (sensors[i].temperature > TEMP_THRESHOLD) {
            printf("Warning: Sensor %d has exceeded the temperature threshold! Temperature: %.2f °F\n", sensors[i].id, sensors[i].temperature);
        }
    }
}

int main() {
    Sensor sensors[MAX_SENSORS];
    srand(time(NULL)); // Seed random number generator
    initialize_sensors(sensors, MAX_SENSORS);

    printf("Temperature Monitoring System Starting...\n");
    
    while (1) {
        for (int i = 0; i < MAX_SENSORS; i++) {
            simulate_sensor_reading(&sensors[i]);
        }
        
        log_temperature(sensors, MAX_SENSORS);
        check_temperature(sensors, MAX_SENSORS);
        
        sleep(SENSOR_READING_INTERVAL);
    }

    return 0;
}