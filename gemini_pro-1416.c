//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>

// Temperature sensor data
typedef struct {
    float temperature;
    time_t timestamp;
} temperature_data_t;

// Function to generate random temperature data
temperature_data_t generate_temperature_data() {
    // Seed the random number generator
    srand(time(NULL));

    // Generate a random temperature between 0 and 100 degrees Celsius
    float temperature = (float)rand() / RAND_MAX * 100;

    // Generate a random timestamp
    time_t timestamp = time(NULL);

    // Return the temperature data
    return (temperature_data_t){temperature, timestamp};
}

// Function to print the temperature data
void print_temperature_data(temperature_data_t data) {
    // Print the temperature and timestamp
    printf("Temperature: %.2f degrees Celsius\n", data.temperature);
    printf("Timestamp: %s\n", ctime(&data.timestamp));
}

// Main function
int main() {
    // Initialize the temperature sensor
    printf("Initializing temperature sensor...\n");

    // Generate random temperature data
    temperature_data_t data = generate_temperature_data();

    // Print the temperature data
    printf("\nTemperature data:\n");
    print_temperature_data(data);

    // Monitor the temperature for 10 seconds
    printf("\nMonitoring temperature for 10 seconds...\n");
    for (int i = 0; i < 10; i++) {
        // Generate random temperature data
        data = generate_temperature_data();

        // Print the temperature data
        print_temperature_data(data);

        // Sleep for 1 second
        sleep(1);
    }

    // Deinitialize the temperature sensor
    printf("\nDeinitializing temperature sensor...\n");

    return 0;
}