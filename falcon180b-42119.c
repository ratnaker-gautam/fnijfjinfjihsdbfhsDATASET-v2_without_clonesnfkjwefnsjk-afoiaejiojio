//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_SAMPLES 100
#define SAMPLE_INTERVAL 1 // in seconds

double temperature_array[NUM_SAMPLES];
int index = 0;

void read_temperature() {
    double temp;
    FILE *fp;

    fp = fopen("temperature.txt", "r");
    if (fp == NULL) {
        printf("Error: could not open temperature file.\n");
        exit(1);
    }

    fscanf(fp, "%lf", &temp);
    fclose(fp);

    temperature_array[index] = temp;
    index = (index + 1) % NUM_SAMPLES;
}

void calculate_average() {
    double sum = 0;
    int count = 0;

    for (int i = 0; i < NUM_SAMPLES; i++) {
        if (temperature_array[i]!= 0) {
            sum += temperature_array[i];
            count++;
        }
    }

    double average = sum / count;
    printf("Average temperature: %.2lf\n", average);
}

void main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_SAMPLES; i++) {
        double rand_temp = rand() % 50 + 20; // generate random temperature between 20 and 70 degrees
        temperature_array[i] = rand_temp;
    }

    while (1) {
        read_temperature();
        calculate_average();
        sleep(SAMPLE_INTERVAL);
    }

    return 0;
}