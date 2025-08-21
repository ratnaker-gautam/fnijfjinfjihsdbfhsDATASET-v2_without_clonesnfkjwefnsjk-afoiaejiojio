//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_TEMP_SAMPLES 100
#define TEMP_SAMPLE_INTERVAL 5 // in seconds

// Function to read temperature from the sensor
float read_temperature() {
    float temp = 0.0;
    // implement sensor reading code here
    return temp;
}

// Function to calculate the average temperature over a certain period
float calculate_average_temperature(int num_samples, float *temp_samples) {
    float avg_temp = 0.0;
    for (int i = 0; i < num_samples; i++) {
        avg_temp += temp_samples[i];
    }
    avg_temp /= num_samples;
    return avg_temp;
}

// Function to display the temperature in a user-friendly format
void display_temperature(float temp) {
    if (temp < 0) {
        printf("Temperature is below freezing point.\n");
    } else if (temp >= 0 && temp < 25) {
        printf("Temperature is cool.\n");
    } else if (temp >= 25 && temp < 30) {
        printf("Temperature is comfortable.\n");
    } else {
        printf("Temperature is hot.\n");
    }
}

int main() {
    int num_temp_samples = 0;
    float temp_samples[MAX_TEMP_SAMPLES];
    time_t start_time = time(NULL);

    while (num_temp_samples < MAX_TEMP_SAMPLES) {
        float temp = read_temperature();
        temp_samples[num_temp_samples] = temp;
        num_temp_samples++;
        sleep(TEMP_SAMPLE_INTERVAL);
    }

    float avg_temp = calculate_average_temperature(num_temp_samples, temp_samples);
    display_temperature(avg_temp);

    return 0;
}