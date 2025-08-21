//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TEMPERATURES 100
#define INTERVAL_SECONDS 5

int main() {
    int temperature_count = 0;
    double temperatures[MAX_TEMPERATURES];
    time_t start_time, end_time;

    // Initialize temperatures array with zeros
    for (int i = 0; i < MAX_TEMPERATURES; i++) {
        temperatures[i] = 0.0;
    }

    // Get current time as start time
    time(&start_time);

    // Loop until user enters 'q' to quit
    while (1) {
        // Read temperature from user input
        printf("Enter temperature (or 'q' to quit): ");
        char input[10];
        scanf("%s", input);

        if (strcmp(input, "q") == 0) {
            // User wants to quit, exit program
            break;
        } else if (temperature_count >= MAX_TEMPERATURES) {
            // Temperature array is full, ignore this input
            printf("Temperature array is full, ignoring input.\n");
        } else {
            // Add temperature to array
            temperatures[temperature_count] = atof(input);
            temperature_count++;
        }

        // Check if interval has passed
        time_t current_time;
        time(&current_time);
        if (difftime(current_time, start_time) >= INTERVAL_SECONDS) {
            // Calculate average temperature
            double sum = 0.0;
            for (int i = 0; i < temperature_count; i++) {
                sum += temperatures[i];
            }
            double average_temperature = sum / temperature_count;

            // Print average temperature and reset array
            printf("Average temperature over the last %d seconds: %.2f\n", INTERVAL_SECONDS, average_temperature);
            for (int i = 0; i < MAX_TEMPERATURES; i++) {
                temperatures[i] = 0.0;
            }
            temperature_count = 0;

            // Reset start time
            start_time = current_time;
        }
    }

    return 0;
}