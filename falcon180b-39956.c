//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define N 1000 // Number of temperature readings
#define TEMP_MIN -273.15 // Minimum temperature in Celsius
#define TEMP_MAX 1000.0 // Maximum temperature in Celsius

typedef struct {
    double temp;
    time_t time;
} temperature_t;

int main() {
    temperature_t temp_array[N];
    int i, j;
    double sum = 0.0, avg, std_dev;
    time_t start_time, end_time;
    int temp_count = 0;

    srand(time(NULL)); // Seed the random number generator with the current time

    // Initialize the temperature array with random values between TEMP_MIN and TEMP_MAX
    for (i = 0; i < N; i++) {
        temp_array[i].temp = TEMP_MIN + (TEMP_MAX - TEMP_MIN) * rand() / RAND_MAX;
        temp_array[i].time = i * 60; // Assume a temperature reading every minute
    }

    // Sort the temperature array in ascending order of time
    for (i = 0; i < N - 1; i++) {
        for (j = i + 1; j < N; j++) {
            if (temp_array[j].time < temp_array[i].time) {
                temperature_t temp = temp_array[i];
                temp_array[i] = temp_array[j];
                temp_array[j] = temp;
            }
        }
    }

    // Calculate the average temperature and standard deviation
    for (i = 0; i < N; i++) {
        sum += temp_array[i].temp;
        temp_count++;
    }
    avg = sum / temp_count;
    sum = 0.0;
    for (i = 0; i < N; i++) {
        sum += pow(temp_array[i].temp - avg, 2);
    }
    std_dev = sqrt(sum / temp_count);

    // Print the results
    printf("Temperature Monitor\n");
    printf("===================\n");
    printf("Average temperature: %.2f°C\n", avg);
    printf("Standard deviation: %.2f°C\n", std_dev);
    printf("Minimum temperature: %.2f°C\n", TEMP_MIN);
    printf("Maximum temperature: %.2f°C\n", TEMP_MAX);
    printf("Number of temperature readings: %d\n", N);
    printf("Sampling interval: 1 minute\n");

    return 0;
}