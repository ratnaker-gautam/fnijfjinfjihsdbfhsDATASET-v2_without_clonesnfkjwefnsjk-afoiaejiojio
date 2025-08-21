//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

#define MAX_SENSORS 10

// Sensor configuration structure
typedef struct {
    char name[32];          // Sensor name
    int type;               // Sensor type (e.g. DS18B20, LM35)
    uint8_t address[8];     // Sensor address (e.g. I2C address, 1-Wire address)
    float min_temp;         // Minimum temperature threshold
    float max_temp;         // Maximum temperature threshold
    int enabled;            // Sensor enable flag
} sensor_config_t;

// Global sensor configuration array
sensor_config_t sensor_configs[MAX_SENSORS];

// Function to read the temperature from a sensor
float read_temperature(sensor_config_t *sensor) {
    // Specific code to read temperature from the sensor based on its type
    // ...
    return 25.0; // Example temperature value
}

// Function to check if the temperature is within the specified thresholds
int check_temperature(sensor_config_t *sensor, float temperature) {
    if (temperature < sensor->min_temp || temperature > sensor->max_temp) {
        return 1; // Temperature out of range
    }
    return 0; // Temperature within range
}

// Main program
int main(int argc, char **argv) {
    // Parse command-line arguments
    if (argc < 2) {
        printf("Usage: %s <config-file>\n", argv[0]);
        return 1;
    }

    // Load sensor configuration from file
    FILE *config_file = fopen(argv[1], "r");
    if (config_file == NULL) {
        printf("Error opening configuration file\n");
        return 1;
    }

    int num_sensors = 0;
    while (fscanf(config_file, "%s %d %hhx %hhx %hhx %hhx %hhx %hhx %f %f %d\n",
            sensor_configs[num_sensors].name,
            &sensor_configs[num_sensors].type,
            &sensor_configs[num_sensors].address[0],
            &sensor_configs[num_sensors].address[1],
            &sensor_configs[num_sensors].address[2],
            &sensor_configs[num_sensors].address[3],
            &sensor_configs[num_sensors].address[4],
            &sensor_configs[num_sensors].address[5],
            &sensor_configs[num_sensors].address[6],
            &sensor_configs[num_sensors].address[7],
            &sensor_configs[num_sensors].min_temp,
            &sensor_configs[num_sensors].max_temp,
            &sensor_configs[num_sensors].enabled) == 13) {
        num_sensors++;
        if (num_sensors >= MAX_SENSORS) {
            break;
        }
    }
    fclose(config_file);

    // Main monitoring loop
    while (1) {
        // Read temperature from all enabled sensors
        for (int i = 0; i < num_sensors; i++) {
            if (sensor_configs[i].enabled) {
                float temperature = read_temperature(&sensor_configs[i]);

                // Check if temperature is out of range
                int out_of_range = check_temperature(&sensor_configs[i], temperature);

                // Output temperature and alert if out of range
                printf("%s: %.2f°C", sensor_configs[i].name, temperature);
                if (out_of_range) {
                    printf(" (OUT OF RANGE)\n");
                } else {
                    printf("\n");
                }
            }
        }

        // Sleep for a specified interval (e.g. 30 seconds)
        // ...
    }

    return 0;
}