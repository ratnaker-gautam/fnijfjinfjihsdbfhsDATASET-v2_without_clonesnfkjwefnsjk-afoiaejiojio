//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>
#include <math.h>

#define TRUE 1
#define FALSE 0
#define MAX_TEMP_SAMPLES 100

struct temp_sample {
    time_t timestamp;
    double temperature;
};

double get_temperature() {
    // This function should read the current temperature from a sensor
    // and return it as a double value.
    return 0;
}

void save_temp_sample(struct temp_sample* sample) {
    // This function should save the temperature sample to a file or database.
}

int main() {
    srand(time(NULL));
    double temperatures[MAX_TEMP_SAMPLES];
    int num_samples = 0;
    struct temp_sample samples[MAX_TEMP_SAMPLES];

    while (TRUE) {
        double temperature = get_temperature();
        temperatures[num_samples] = temperature;
        num_samples++;

        if (num_samples >= MAX_TEMP_SAMPLES) {
            num_samples = 0;
        }

        for (int i = 0; i < num_samples; i++) {
            double avg_temp = 0;
            for (int j = 0; j < num_samples; j++) {
                avg_temp += temperatures[j];
            }

            avg_temp /= num_samples;

            if (avg_temp > 25) {
                printf("WARNING: Average temperature is %.2f degrees Celsius.\n", avg_temp);
            }
        }

        sleep(5);
    }

    return 0;
}