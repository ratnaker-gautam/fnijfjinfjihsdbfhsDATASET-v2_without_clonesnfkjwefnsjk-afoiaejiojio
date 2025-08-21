//LLAMA2-13B DATASET v1.0 Category: System administration ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define PLANET_DIAMETER 5000.0
#define PROBE_SPEED 10.0
#define SAMPLING_RATE 100.0

// Structure to store probe data
typedef struct {
    double temperature;
    double pressure;
    double composition[3];
} probe_data_t;

// Function to generate random data for the probe
void generate_data(probe_data_t *data) {
    data->temperature = (double)rand() / RAND_MAX * 100.0 - 50.0;
    data->pressure = (double)rand() / RAND_MAX * 1000.0 - 500.0;
    for (int i = 0; i < 3; i++) {
        data->composition[i] = (double)rand() / RAND_MAX * 100.0 - 50.0;
    }
}

// Function to simulate the probe's movement
void move_probe(probe_data_t *data, double distance) {
    double speed = PROBE_SPEED * distance / PLANET_DIAMETER;
    data->temperature += speed * (double)rand() / RAND_MAX * 0.1;
    data->pressure += speed * (double)rand() / RAND_MAX * 0.1;
    for (int i = 0; i < 3; i++) {
        data->composition[i] += speed * (double)rand() / RAND_MAX * 0.1;
    }
}

// Function to print the probe data
void print_data(probe_data_t *data) {
    printf("Temperature: %f C\n", data->temperature);
    printf("Pressure: %f Pa\n", data->pressure);
    for (int i = 0; i < 3; i++) {
        printf("Composition %d: %f%%\n", i + 1, data->composition[i] * 100.0);
    }
}

int main() {
    srand(time(NULL));

    // Create a probe data structure
    probe_data_t data;

    // Generate random data for the probe
    generate_data(&data);

    // Print the initial probe data
    print_data(&data);

    // Simulate the probe's movement over a distance of 1000 km
    for (double distance = 0; distance < 1000.0; distance += SAMPLING_RATE) {
        move_probe(&data, distance);
        generate_data(&data);
    }

    // Print the final probe data
    print_data(&data);

    return 0;
}