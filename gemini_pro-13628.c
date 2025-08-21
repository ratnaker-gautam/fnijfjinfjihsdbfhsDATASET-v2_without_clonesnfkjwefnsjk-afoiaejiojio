//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: innovative
// A Temperature Monitor for the Digital Age

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// The temperature sensor's output
typedef struct {
    float temperature;
    time_t timestamp;
} Sample;

// Initialize the temperature sensor
void init_temp_sensor() {
    // ...
}

// Read the temperature from the sensor
Sample read_temperature() {
    Sample sample;
    // ...
    return sample;
}

// Display the temperature reading
void display_temperature(Sample sample) {
    char timestamp[26];
    ctime_r(&sample.timestamp, timestamp);
    printf("Temperature: %.2f°C at %s", sample.temperature, timestamp);
}

// Alarm if the temperature is too high
void check_temp_alarm(Sample sample, float threshold) {
    if (sample.temperature > threshold) {
        printf("WARNING: Temperature exceeded threshold of %.2f°C\n", threshold);
    }
}

// Main program loop
int main() {
    // Initialize the temperature sensor
    init_temp_sensor();

    // Display a welcome message
    printf("Temperature Monitor Initialized\n");
    printf("-----------------------------\n");

    // Set the temperature threshold
    float threshold = 30.0;

    // Continuously read and display the temperature
    while (1) {
        Sample sample = read_temperature();
        display_temperature(sample);
        check_temp_alarm(sample, threshold);
        printf("\n");
        sleep(1); // Delay for one second
    }

    return 0;
}