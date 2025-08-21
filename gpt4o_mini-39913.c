//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

#define DAYS_IN_YEAR 365
#define TEMP_RANGE 20  // Range of temperature (assuming -10 to 10 for demo purposes)

// Function to generate random temperature data
void generate_temperature_data(int *temperatures, int size) {
    for (int i = 0; i < size; i++) {
        temperatures[i] = (rand() % (TEMP_RANGE * 2 + 1)) - TEMP_RANGE; // Generate temp between -10 and 10
    }
}

// Function to calculate average temperature
double calculate_average(int *temperatures, int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += temperatures[i];
    }
    return (double) sum / size;
}

// Function to find the maximum temperature
int find_maximum(int *temperatures, int size) {
    int max_temp = temperatures[0];
    for (int i = 1; i < size; i++) {
        if (temperatures[i] > max_temp) {
            max_temp = temperatures[i];
        }
    }
    return max_temp;
}

// Function to find the minimum temperature
int find_minimum(int *temperatures, int size) {
    int min_temp = temperatures[0];
    for (int i = 1; i < size; i++) {
        if (temperatures[i] < min_temp) {
            min_temp = temperatures[i];
        }
    }
    return min_temp;
}

// Function to generate histogram data
void generate_histogram(int *temperatures, int size) {
    int histogram[TEMP_RANGE * 2 + 1] = {0}; // Holds counts for temperatures from -10 to 10

    for (int i = 0; i < size; i++) {
        histogram[temperatures[i] + TEMP_RANGE]++;
    }

    printf("\nTemperature Histogram:\n");
    for (int i = 0; i < TEMP_RANGE * 2 + 1; i++) {
        printf("%+d°C: ", i - TEMP_RANGE);
        for (int j = 0; j < histogram[i]; j++) {
            printf("*");
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL)); // Seed with current time for random temperature generation

    int temperatures[DAYS_IN_YEAR];

    // Step 1: Generate the temperature data
    generate_temperature_data(temperatures, DAYS_IN_YEAR);
    
    // Step 2: Analyze the temperature data
    double average_temp = calculate_average(temperatures, DAYS_IN_YEAR);
    int max_temp = find_maximum(temperatures, DAYS_IN_YEAR);
    int min_temp = find_minimum(temperatures, DAYS_IN_YEAR);

    // Step 3: Displaying the results
    printf("Temperature Data Analysis for the Year:\n");
    printf("--------------------------------------------------\n");
    printf("Average Temperature: %.2f°C\n", average_temp);
    printf("Maximum Temperature: %d°C\n", max_temp);
    printf("Minimum Temperature: %d°C\n", min_temp);
    
    // Step 4: Generate and display the histogram
    generate_histogram(temperatures, DAYS_IN_YEAR);

    return 0;
}