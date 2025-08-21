//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <unistd.h>
#include <time.h>

#define NUM_SENSORS 5
#define LOG_FILE "temperature_log.txt"

// Structure to hold sensor data
typedef struct {
    int sensor_id;
    double temperature;
} SensorData;

// Function to simulate reading temperature from a sensor
double read_temperature(int sensor_id) {
    // Simulate varying temperatures
    return (rand() % 3000) / 100.0; // Returns temperature between 0.0 to 30.0
}

// Thread function for each sensor
void* sensor_thread(void* arg) {
    SensorData* sensor = (SensorData*)arg;
    FILE* log_file;
    
    while (1) {
        sensor->temperature = read_temperature(sensor->sensor_id);
        
        // Log temperature to file
        log_file = fopen(LOG_FILE, "a");
        if(log_file) {
            fprintf(log_file, "Sensor %d: %.2f°C\n", sensor->sensor_id, sensor->temperature);
            fclose(log_file);
        } else {
            perror("Error opening log file");
        }
        
        // Sleep for a random time (1-5 seconds) before reading again
        usleep((rand() % 5000 + 1000) * 1000); // 1 - 5 seconds
    }
    return NULL;
}

// Main function
int main() {
    pthread_t sensors[NUM_SENSORS];
    SensorData sensor_data[NUM_SENSORS];
    
    srand(time(NULL)); // Seed random number generator

    // Create sensor threads
    for (int i = 0; i < NUM_SENSORS; ++i) {
        sensor_data[i].sensor_id = i + 1; // Sensor IDs start from 1
        if (pthread_create(&sensors[i], NULL, sensor_thread, &sensor_data[i]) != 0) {
            perror("Failed to create sensor thread");
            exit(EXIT_FAILURE);
        }
    }
    
    // Main thread displays temperatures every 10 seconds
    while (1) {
        printf("\nCurrent Temperatures:\n");
        for (int i = 0; i < NUM_SENSORS; ++i) {
            printf("Sensor %d: %.2f°C\n", sensor_data[i].sensor_id, sensor_data[i].temperature);
        }
        printf("----------------------------------\n");
        
        // Sleep for 10 seconds before next display
        sleep(10);
    }

    // Join threads (although they run indefinitely in this example)
    for (int i = 0; i < NUM_SENSORS; ++i) {
        pthread_join(sensors[i], NULL);
    }

    return 0;
}