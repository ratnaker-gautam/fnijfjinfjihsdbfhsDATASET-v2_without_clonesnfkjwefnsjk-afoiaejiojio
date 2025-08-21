//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>  // for sleep()
#include <signal.h>
#include <time.h>

#define MAX_SENSORS 10
#define TEMP_THRESHOLD 30.0

typedef struct {
    int id;
    float temperature;
} Sensor;

void handle_signal(int signal);
void read_temperature(Sensor* sensor);
void display_temperature(Sensor* sensors, int num_sensors);
void monitor_sensors(Sensor* sensors, int num_sensors, int interval);

volatile sig_atomic_t running = 1;

int main() {
    signal(SIGINT, handle_signal);

    Sensor sensors[MAX_SENSORS];
    int num_sensors = MAX_SENSORS;
    
    // Initialize sensors
    for (int i = 0; i < num_sensors; i++) {
        sensors[i].id = i + 1;
        sensors[i].temperature = 0.0;
    }

    int interval = 2; // Interval in seconds for updates
    monitor_sensors(sensors, num_sensors, interval);

    return 0;
}

void handle_signal(int signal) {
    running = 0; // Set running to false to exit the loop
}

void read_temperature(Sensor* sensor) {
    // Simulate reading temperature from a sensor
    sensor->temperature = (rand() % 10000) / 100.0; // Random temperature between 0.0 and 99.99
}

void display_temperature(Sensor* sensors, int num_sensors) {
    printf("\nCurrent Temperature Readings:\n");
    printf("Sensor ID\tTemperature (°C)\n");
    printf("------------------------------\n");
    
    for (int i = 0; i < num_sensors; i++) {
        printf("%d\t\t%.2f\n", sensors[i].id, sensors[i].temperature);
        
        // Check for temperature threshold
        if (sensors[i].temperature > TEMP_THRESHOLD) {
            printf("Warning! Sensor %d exceeds temperature threshold!\n", sensors[i].id);
        }
    }
    printf("------------------------------\n");
}

void monitor_sensors(Sensor* sensors, int num_sensors, int interval) {
    printf("Monitoring sensors. Press Ctrl+C to stop.\n");
    
    while (running) {
        // Read temperatures from each sensor
        for (int i = 0; i < num_sensors; i++) {
            read_temperature(&sensors[i]);
        }
        
        display_temperature(sensors, num_sensors);
        sleep(interval); // Wait for the specified interval
    }

    printf("Monitoring stopped. Exiting program.\n");
}