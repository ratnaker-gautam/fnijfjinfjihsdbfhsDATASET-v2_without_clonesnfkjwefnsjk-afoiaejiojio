//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_SENSORS 5
#define THRESHOLD 75.0 // temperature threshold in Fahrenheit

// Function to generate random temperatures
float generate_random_temperature() {
    return (rand() % 100) + (rand() % 100) / 100.0; // Random temperature between 0.0 and 99.99
}

// Structure to hold temperature sensor data
typedef struct {
    int id;
    float temperature;
    int alert;
} TemperatureSensor;

// Function to initialize sensors
void initialize_sensors(TemperatureSensor *sensors, int count) {
    for (int i = 0; i < count; i++) {
        sensors[i].id = i + 1; // Assigning sensor IDs starting from 1
        sensors[i].temperature = 0.0f;
        sensors[i].alert = 0; // No alert at initialization
    }
}

// Function to display the temperature readings
void display_readings(TemperatureSensor *sensors, int count) {
    printf("\n--- Temperature Readings ---\n");
    for (int i = 0; i < count; i++) {
        printf("Sensor %d: %.2f°F - %s\n", 
               sensors[i].id, 
               sensors[i].temperature, 
               sensors[i].alert ? "Alert! High Temp!" : "Normal");
    }
    printf("---------------------------\n");
}

// Function to check and update alerts
void check_alerts(TemperatureSensor *sensors, int count) {
    for (int i = 0; i < count; i++) {
        if (sensors[i].temperature > THRESHOLD) {
            sensors[i].alert = 1; // Trigger alert
        } else {
            sensors[i].alert = 0; // Reset alert
        }
    }
}

// Main function to run the temperature monitor
int main() {
    srand(time(NULL)); // Seed for random number generation
    TemperatureSensor sensors[MAX_SENSORS];
    initialize_sensors(sensors, MAX_SENSORS);
    
    // Infinite loop for continuous monitoring
    while (1) {
        printf("Updating sensor temperatures...\n");
        
        // Generate random temperatures for each sensor
        for (int i = 0; i < MAX_SENSORS; i++) {
            sensors[i].temperature = generate_random_temperature();
        }
        
        // Check for alerts
        check_alerts(sensors, MAX_SENSORS);
        
        // Display the readings
        display_readings(sensors, MAX_SENSORS);
        
        // Wait for a while before the next update
        sleep(3); // Sleep for 3 seconds
    }
    
    return 0;
}