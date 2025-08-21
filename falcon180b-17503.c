//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_TEMPERATURES 100

// Structure to hold temperature data
typedef struct {
    int temperature;
    time_t timestamp;
} TemperatureData;

// Function to print the current temperature
void print_temperature(float temperature) {
    printf("Current temperature: %.2f\n", temperature);
}

// Function to print the temperature history
void print_temperature_history(TemperatureData *history, int num_temperatures) {
    printf("Temperature history:\n");
    for (int i = 0; i < num_temperatures; i++) {
        printf("%d: %.2f\n", i+1, history[i].temperature);
    }
}

// Function to read temperature data from a file
int read_temperature_data(FILE *file, TemperatureData *history, int max_temperatures) {
    int num_temperatures = 0;
    rewind(file);
    while (num_temperatures < max_temperatures && fscanf(file, "%d %ld", &history[num_temperatures].temperature, &history[num_temperatures].timestamp) == 2) {
        num_temperatures++;
    }
    return num_temperatures;
}

// Function to write temperature data to a file
void write_temperature_data(FILE *file, TemperatureData *history, int num_temperatures) {
    for (int i = 0; i < num_temperatures; i++) {
        fprintf(file, "%d %ld\n", history[i].temperature, history[i].timestamp);
    }
}

int main() {
    TemperatureData temperature_history[MAX_TEMPERATURES];
    int num_temperatures = 0;

    // Read temperature data from file
    FILE *file = fopen("temperature_data.txt", "r");
    if (file!= NULL) {
        num_temperatures = read_temperature_data(file, temperature_history, MAX_TEMPERATURES);
        fclose(file);
    }

    // Monitor temperature
    while (1) {
        float current_temperature = (rand() % 100) / 100.0;
        print_temperature(current_temperature);

        // Append current temperature to history
        if (num_temperatures < MAX_TEMPERATURES) {
            temperature_history[num_temperatures].temperature = current_temperature;
            temperature_history[num_temperatures].timestamp = time(NULL);
            num_temperatures++;
        }

        // Write updated temperature history to file
        write_temperature_data("temperature_data.txt", temperature_history, num_temperatures);

        // Sleep for 5 seconds before taking another measurement
        sleep(5);
    }

    return 0;
}