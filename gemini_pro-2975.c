//GEMINI-pro DATASET v1.0 Category: Temperature monitor ; Style: dynamic
// Dynamic Temperature Monitor using C

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Random temperature generation function
float generate_temperature() {
    return (float)(rand() % 50) + 20.0;  // Generate a random temperature between 20 and 70 degrees Celsius
}

// Main program
int main() {
    // Variables to store temperature data
    int num_data_points = 100;  // Number of data points to generate
    float temp_history[num_data_points];  // Array to store temperature history
    float max_temp = 0.0;  // Maximum temperature recorded
    float min_temp = 100.0;  // Minimum temperature recorded

    // Generate random temperature data
    srand(time(NULL));  // Initialize random number generator with current time as seed
    for (int i = 0; i < num_data_points; i++) {
        temp_history[i] = generate_temperature();
    }

    // Display temperature history data
    printf("Temperature History:\n");
    for (int i = 0; i < num_data_points; i++) {
        printf("Data point %d: %.2f degrees Celsius\n", i + 1, temp_history[i]);
    }

    // Calculate and display maximum and minimum temperatures
    for (int i = 0; i < num_data_points; i++) {
        if (temp_history[i] > max_temp) {
            max_temp = temp_history[i];
        }
        if (temp_history[i] < min_temp) {
            min_temp = temp_history[i];
        }
    }
    printf("\nMaximum temperature: %.2f degrees Celsius\n", max_temp);
    printf("Minimum temperature: %.2f degrees Celsius\n", min_temp);

    // Generate and display a dynamic bar chart of temperature data
    printf("\nTemperature Bar Chart:\n");
    for (int i = 0; i < num_data_points; i++) {
        printf("%2d-%2d: ", i * 5, (i + 1) * 5);
        for (int j = 0; j < (int)(temp_history[i] / 2.0); j++) {
            printf("=");
        }
        printf("\n");
    }

    return 0;
}