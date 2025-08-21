//GPT-4o-mini DATASET v1.0 Category: Benchmarking ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

// Function to generate random weather data
float generate_random_temperature() {
    return (rand() % 300) / 10.0f; // Generates a float between 0.0 and 30.0 degrees Celsius
}

float generate_random_humidity() {
    return rand() % 101; // Generates humidity percentage from 0 to 100
}

// Function to calculate the heat index
float calculate_heat_index(float temperature, float humidity) {
    return (float)(-42.379 + 2.04901523 * temperature + 10.14333127 * humidity
            - 0.22475541 * temperature * humidity - 0.00683783 * temperature * temperature
            - 0.05481717 * humidity * humidity + 0.00122874 * temperature * temperature * humidity
            + 0.00085282 * temperature * humidity * humidity - 0.00000199 * temperature * temperature * humidity * humidity);
}

// Function to benchmark the execution time of heat index calculation
void benchmark_heat_index(int iterations) {
    clock_t start_time = clock();
    
    for (int i = 0; i < iterations; i++) {
        float temp = generate_random_temperature();
        float humidity = generate_random_humidity();
        float heat_index = calculate_heat_index(temp, humidity);
        printf("Iteration %d: Temperature: %.1f °C, Humidity: %.1f%%, Heat Index: %.1f\n",
                i + 1, temp, humidity, heat_index);
    }
    
    clock_t end_time = clock();
    double cpu_time_used = ((double)(end_time - start_time)) / CLOCKS_PER_SEC;
    
    printf("\nTotal Time for %d iterations: %.4f seconds\n", iterations, cpu_time_used);
}

// Function to display a weather report
void display_weather_report(int total_days) {
    printf("=== Whimsical Weather Report ===\n");
    for (int day = 1; day <= total_days; day++) {
        float temperature = generate_random_temperature();
        float humidity = generate_random_humidity();
        printf("Day %d - Temp: %.1f °C, Humidity: %.1f%%\n", day, temperature, humidity);
    }
    printf("====================================\n");
}

int main() {
    srand(time(0)); // Seed the random number generator
    
    int iterations = 10; // Number of heat index calculations to benchmark
    int total_days = 7;  // Simulating a week's weather report
    
    display_weather_report(total_days); // Display the whimsical weather
    
    printf("\n== Benchmarking Heat Index Calculation ==\n");
    benchmark_heat_index(iterations); // Benchmark the heat index calculation

    return 0;
}