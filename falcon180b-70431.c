//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SAMPLES 100
#define SAMPLE_INTERVAL 1 // in seconds

double get_temperature() {
    double temperature = 0.0;
    // Add your code here to get the temperature value
    return temperature;
}

void print_results(double *temperatures, int num_samples) {
    double min_temp = temperatures[0];
    double max_temp = temperatures[0];
    double avg_temp = 0.0;

    for (int i = 0; i < num_samples; i++) {
        if (temperatures[i] < min_temp) {
            min_temp = temperatures[i];
        }
        if (temperatures[i] > max_temp) {
            max_temp = temperatures[i];
        }
        avg_temp += temperatures[i];
    }

    avg_temp /= num_samples;

    printf("Minimum temperature: %.2f\n", min_temp);
    printf("Maximum temperature: %.2f\n", max_temp);
    printf("Average temperature: %.2f\n", avg_temp);
}

int main() {
    double temperatures[NUM_SAMPLES];
    int num_samples = 0;

    srand(time(NULL));

    while (num_samples < NUM_SAMPLES) {
        double temperature = get_temperature();
        temperatures[num_samples] = temperature;
        num_samples++;

        if (num_samples == NUM_SAMPLES) {
            break;
        }

        sleep(SAMPLE_INTERVAL);
    }

    print_results(temperatures, num_samples);

    return 0;
}