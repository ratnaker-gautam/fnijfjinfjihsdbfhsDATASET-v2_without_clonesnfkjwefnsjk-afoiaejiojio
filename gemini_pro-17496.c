//GEMINI-pro DATASET v1.0 Category: Fitness Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

// Structure to store sensor data
typedef struct {
    int heart_rate;
    int steps;
    int distance;
    int calories;
} sensor_data_t;

// Function to simulate sensor data generation
sensor_data_t generate_sensor_data() {
    sensor_data_t data;

    // Generate random heart rate between 60 and 100 bpm
    data.heart_rate = 60 + rand() % 41;

    // Generate random number of steps between 0 and 10,000
    data.steps = rand() % 10001;

    // Calculate distance based on steps and assume each step is 0.5 meters
    data.distance = data.steps * 0.5;

    // Calculate calories burned based on distance and assume 100 calories per kilometer
    data.calories = data.distance * 100 / 1000;

    return data;
}

// Function to display sensor data in a scientific format
void display_sensor_data(sensor_data_t data) {
    printf("Heart Rate: %.2f bpm\n", data.heart_rate / 60.0);
    printf("Steps: %.0f\n", data.steps);
    printf("Distance: %.2f km\n", data.distance / 1000.0);
    printf("Calories: %.0f kcal\n", data.calories);
}

// Function to start fitness tracking
void start_fitness_tracking() {
    // Initialize random seed
    srand(time(NULL));

    // Continuously generate and display sensor data
    while (true) {
        sensor_data_t data = generate_sensor_data();
        display_sensor_data(data);
        sleep(1);
    }
}

int main() {
    start_fitness_tracking();
    return 0;
}