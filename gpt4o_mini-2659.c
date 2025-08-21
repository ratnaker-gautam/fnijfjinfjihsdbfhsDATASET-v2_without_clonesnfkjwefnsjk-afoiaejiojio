//GPT-4o-mini DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <stdbool.h>

#define MAX_SENSORS 5
#define TEMP_THRESHOLD_HIGH 75.0    // High temperature threshold (Celsius)
#define TEMP_THRESHOLD_LOW 15.0      // Low temperature threshold (Celsius)
#define SENSOR_PREFIX "/sys/bus/w1/devices/"
#define SENSOR_FILE "/w1_slave"

// Structure to hold the temperature sensor information
typedef struct {
    char id[20];
    float temperature;
} TemperatureSensor;

// Function to read temperature from the sensor
float read_temperature(const char* sensor_path) {
    FILE *fp;
    char buffer[256];
    char *temperature_str;
    float temperature = 0.0;

    // Construct the full path to the sensor data file
    char full_path[50];
    snprintf(full_path, sizeof(full_path), "%s%s", sensor_path, SENSOR_FILE);

    // Open the sensor file for reading
    fp = fopen(full_path, "r");
    if (fp == NULL) {
        perror("Failed to read from sensor file");
        return -1; // Return a special value to indicate a failure
    }

    // Read the file line by line
    while (fgets(buffer, sizeof(buffer), fp)) {
        // Look for the line that contains the temperature data
        if (strstr(buffer, "t=") != NULL) {
            temperature_str = strstr(buffer, "t=");
            if (temperature_str != NULL) {
                // Convert temperature string to float
                temperature = atof(temperature_str + 2) / 1000.0; // Convert to Celsius
            }
            break;
        }
    }

    fclose(fp);
    return temperature;
}

// Function to generate a temperature sensor's path
void generate_sensor_path(char* path, const char* id) {
    snprintf(path, 50, "%s%s", SENSOR_PREFIX, id);
}

// Function to check if the temperature is within safe limits
bool is_temperature_safe(float temperature) {
    if (temperature > TEMP_THRESHOLD_HIGH) {
        printf("Warning: High temperature detected: %.2f°C\n", temperature);
        return false;
    } else if (temperature < TEMP_THRESHOLD_LOW) {
        printf("Warning: Low temperature detected: %.2f°C\n", temperature);
        return false;
    }
    return true;
}

// Function to monitor the temperature sensors
void monitor_temperature(TemperatureSensor sensors[], int num_sensors) {
    while (true) {
        for (int i = 0; i < num_sensors; i++) {
            sensors[i].temperature = read_temperature(sensors[i].id);
            if (sensors[i].temperature != -1) {
                printf("Sensor ID: %s, Temperature: %.2f°C\n", sensors[i].id, sensors[i].temperature);
                is_temperature_safe(sensors[i].temperature);
            }
        }
        sleep(5); // Sleep for 5 seconds before the next reading
    }
}

int main() {
    TemperatureSensor sensors[MAX_SENSORS];

    // You can replace these IDs with real sensor IDs connected to your system
    const char *sensor_ids[MAX_SENSORS] = {
        "28-000010d1c6a7", // Example sensor 1
        "28-000010d1c7f3", // Example sensor 2
        "28-000010d1c8e1", // Example sensor 3
        "28-000010d1c9f2", // Example sensor 4
        "28-000010d1ca84"  // Example sensor 5
    };

    // Initialize sensor data
    for (int i = 0; i < MAX_SENSORS; i++) {
        strncpy(sensors[i].id, sensor_ids[i], sizeof(sensors[i].id));
    }

    printf("Starting temperature monitoring...\n");
    monitor_temperature(sensors, MAX_SENSORS);

    return 0;
}