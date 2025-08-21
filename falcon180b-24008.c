//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <math.h>

#define NUM_SAMPLES 1000
#define SAMPLE_RATE 1000

typedef struct {
    double temperature;
    time_t timestamp;
} Sample;

int main() {
    FILE *fp;
    Sample samples[NUM_SAMPLES];
    int i;
    double avg_temp, max_temp, min_temp;

    fp = fopen("temperature.dat", "w");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file.\n");
        exit(1);
    }

    srand(time(NULL));

    for (i = 0; i < NUM_SAMPLES; i++) {
        samples[i].temperature = rand() % 100;
        samples[i].timestamp = time(NULL);
        fprintf(fp, "%lf %ld\n", samples[i].temperature, samples[i].timestamp);
    }

    fclose(fp);

    fp = fopen("temperature.dat", "r");
    if (fp == NULL) {
        fprintf(stderr, "Error: could not open file.\n");
        exit(1);
    }

    avg_temp = 0;
    max_temp = -999999;
    min_temp = 999999;

    while (fscanf(fp, "%lf %ld", &samples[i].temperature, &samples[i].timestamp)!= EOF) {
        avg_temp += samples[i].temperature;

        if (samples[i].temperature > max_temp) {
            max_temp = samples[i].temperature;
        }

        if (samples[i].temperature < min_temp) {
            min_temp = samples[i].temperature;
        }

        i++;
    }

    avg_temp /= NUM_SAMPLES;

    printf("Average temperature: %.2lf\n", avg_temp);
    printf("Maximum temperature: %.2lf\n", max_temp);
    printf("Minimum temperature: %.2lf\n", min_temp);

    fclose(fp);

    return 0;
}