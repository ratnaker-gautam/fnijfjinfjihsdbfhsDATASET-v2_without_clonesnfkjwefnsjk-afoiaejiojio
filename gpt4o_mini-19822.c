//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENSORS 5
#define LOG_FILE "temperature_log.txt"

typedef struct {
    int id;
    float temperature;
    time_t timestamp;
} SensorReading;

void log_temperature(SensorReading reading) {
    FILE *file = fopen(LOG_FILE, "a");
    if (file != NULL) {
        fprintf(file, "Sensor ID: %d, Temperature: %.2f, Timestamp: %ld\n",
                reading.id, reading.temperature, reading.timestamp);
        fclose(file);
    } else {
        perror("Error opening log file");
    }
}

float read_sensor(int sensor_id) {
    // Simulate reading temperature from a sensor
    float temperature = ((float)rand() / (float)(RAND_MAX)) * 100; // Random temperature between 0 and 100
    return temperature;
}

void display_reading(SensorReading reading) {
    printf("Sensor ID: %d | Temperature: %.2f °C | Time: %s",
           reading.id, reading.temperature, ctime(&reading.timestamp));
}

int main() {
    srand(time(NULL)); // Seed random number generator
    
    printf("------ Temperature Monitoring System ------\n");
    
    while (1) {
        for (int i = 0; i < MAX_SENSORS; i++) {
            SensorReading reading;
            reading.id = i + 1; // Sensor ID starting from 1
            reading.temperature = read_sensor(i);
            reading.timestamp = time(NULL);
            
            log_temperature(reading);
            display_reading(reading);
        }
        
        printf("-------------------------------------------\n");
        sleep(5); // Wait for 5 seconds before the next reading
    }

    return 0;
}