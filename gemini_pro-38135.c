//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Define the configuration options
#define CONFIG_TEMPERATURE_SENSOR "DS18B20"
#define CONFIG_TEMPERATURE_UNITS "CELSIUS"
#define CONFIG_LOG_INTERVAL 600
#define CONFIG_LOG_FILE "temperature.log"

// Define the temperature sensor interface
typedef struct {
    int (*init)(void);
    int (*read_temperature)(float *temperature, int units);
} temperature_sensor_interface;

// Define the DS18B20 temperature sensor
static int ds18b20_init(void) {
    // Initialize the DS18B20 temperature sensor
    return 0;
}

static int ds18b20_read_temperature(float *temperature, int units) {
    // Read the temperature from the DS18B20 temperature sensor
    *temperature = 25.0;
    return 0;
}

// Define the temperature sensor interface for the DS18B20 temperature sensor
static temperature_sensor_interface ds18b20_interface = {
    .init = ds18b20_init,
    .read_temperature = ds18b20_read_temperature,
};

// Define the main function
int main(void) {
    // Initialize the temperature sensor
    if (ds18b20_interface.init() != 0) {
        fprintf(stderr, "Error initializing the temperature sensor\n");
        return EXIT_FAILURE;
    }

    // Open the log file
    FILE *log_file = fopen(CONFIG_LOG_FILE, "w");
    if (log_file == NULL) {
        fprintf(stderr, "Error opening the log file\n");
        return EXIT_FAILURE;
    }

    // Log the initial temperature
    float temperature;
    if (ds18b20_interface.read_temperature(&temperature, CONFIG_TEMPERATURE_UNITS) != 0) {
        fprintf(stderr, "Error reading the temperature from the sensor\n");
        return EXIT_FAILURE;
    }
    fprintf(log_file, "%.2f %s\n", temperature, CONFIG_TEMPERATURE_UNITS);

    // Loop forever, logging the temperature at regular intervals
    while (1) {
        // Sleep for the configured interval
        sleep(CONFIG_LOG_INTERVAL);

        // Read the temperature from the sensor
        if (ds18b20_interface.read_temperature(&temperature, CONFIG_TEMPERATURE_UNITS) != 0) {
            fprintf(stderr, "Error reading the temperature from the sensor\n");
            return EXIT_FAILURE;
        }

        // Log the temperature
        fprintf(log_file, "%.2f %s\n", temperature, CONFIG_TEMPERATURE_UNITS);
    }

    // Close the log file
    fclose(log_file);

    return EXIT_SUCCESS;
}