//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_TEMP_SAMPLES 100
#define MAX_TEMP_SAMPLES_TIME 60

/* Function to read temperature from sensor */
float read_temperature() {
    return rand() % 40 + 20; // simulate random temperature between 20 and 40 degrees Celsius
}

/* Function to print temperature report */
void print_temperature_report(float *temp_samples, int num_samples) {
    float avg_temp = 0.0;
    float max_temp = temp_samples[0];
    float min_temp = temp_samples[0];
    float temp_diff = 0.0;

    for (int i = 0; i < num_samples; i++) {
        avg_temp += temp_samples[i];
        if (temp_samples[i] > max_temp) {
            max_temp = temp_samples[i];
        }
        if (temp_samples[i] < min_temp) {
            min_temp = temp_samples[i];
        }
    }

    avg_temp /= num_samples;
    temp_diff = max_temp - min_temp;

    printf("Temperature Report:\n");
    printf("---------------------\n");
    printf("Average Temperature: %.2f°C\n", avg_temp);
    printf("Minimum Temperature: %.2f°C\n", min_temp);
    printf("Maximum Temperature: %.2f°C\n", max_temp);
    printf("Temperature Difference: %.2f°C\n", temp_diff);
}

/* Function to simulate temperature sensor readings */
void simulate_temperature_sensor() {
    float temp_samples[MAX_TEMP_SAMPLES];
    int num_samples = 0;
    time_t start_time, end_time;

    srand(time(NULL));

    start_time = time(NULL);

    while (num_samples < MAX_TEMP_SAMPLES || (num_samples < MAX_TEMP_SAMPLES_TIME && (end_time - start_time) < MAX_TEMP_SAMPLES_TIME)) {
        temp_samples[num_samples++] = read_temperature();
        usleep(100000); // wait for 100ms before taking next reading
    }

    print_temperature_report(temp_samples, num_samples);
}

int main() {
    simulate_temperature_sensor();

    return 0;
}