//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_SAMPLES 100

struct sample {
    double temperature;
    time_t timestamp;
};

int main() {
    double current_temperature = 0.0;
    double min_temperature = 100.0;
    double max_temperature = -100.0;
    double avg_temperature = 0.0;
    int sample_count = 0;
    struct sample samples[MAX_SAMPLES];
    FILE *csv_file = NULL;

    // Initialize random seed
    srand(time(NULL));

    // Loop indefinitely
    while (1) {
        // Generate random temperature between -50 and 50 degrees Celsius
        current_temperature = (double)rand() / RAND_MAX * 100.0 - 50.0;

        // Update min and max temperatures
        if (current_temperature < min_temperature) {
            min_temperature = current_temperature;
        }
        if (current_temperature > max_temperature) {
            max_temperature = current_temperature;
        }

        // Add current temperature to array of samples
        if (sample_count >= MAX_SAMPLES) {
            sample_count = 0;
        }
        samples[sample_count].temperature = current_temperature;
        samples[sample_count].timestamp = time(NULL);
        sample_count++;

        // Calculate average temperature
        avg_temperature = 0.0;
        for (int i = 0; i < sample_count; i++) {
            avg_temperature += samples[i].temperature;
        }
        avg_temperature /= sample_count;

        // Print current temperature, min/max temperatures, and average temperature
        printf("Current temperature: %.2f degrees Celsius\n", current_temperature);
        printf("Minimum temperature: %.2f degrees Celsius\n", min_temperature);
        printf("Maximum temperature: %.2f degrees Celsius\n", max_temperature);
        printf("Average temperature: %.2f degrees Celsius\n", avg_temperature);

        // Write data to CSV file
        csv_file = fopen("temperature_data.csv", "a");
        if (csv_file!= NULL) {
            fprintf(csv_file, "%.2f,%.2f,%.2f\n", current_temperature, min_temperature, max_temperature);
            fclose(csv_file);
        }

        // Sleep for 1 second
        sleep(1);
    }

    return 0;
}