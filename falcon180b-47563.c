//Falcon-180B DATASET v1.0 Category: Temperature monitor ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define NUM_SAMPLES 100
#define SAMPLE_RATE 10
#define MAX_TEMP 100
#define MIN_TEMP -100
#define TEMP_STEP 0.1
#define TEMP_RANGE (MAX_TEMP - MIN_TEMP)

double get_temp(int index) {
    return (double)index * TEMP_STEP + MIN_TEMP;
}

void print_temp(double temp) {
    if (temp >= MAX_TEMP) {
        printf("%.0f\u00B0C\t", MAX_TEMP);
    } else if (temp <= MIN_TEMP) {
        printf("%.0f\u00B0C\t", MIN_TEMP);
    } else {
        printf("%.1f\u00B0C\t", temp);
    }
}

int main() {
    int i, j;
    double temp;
    time_t start_time, end_time;
    double elapsed_time;
    double temp_data[NUM_SAMPLES];

    srand(time(NULL));

    // Initialize temperature data
    for (i = 0; i < NUM_SAMPLES; i++) {
        temp_data[i] = get_temp(i);
    }

    // Print initial temperature data
    printf("Initial Temperature Data:\n");
    for (i = 0; i < NUM_SAMPLES; i++) {
        print_temp(temp_data[i]);
    }
    printf("\n");

    // Simulate temperature changes
    for (i = 0; i < NUM_SAMPLES; i++) {
        temp = temp_data[i];
        for (j = 0; j < SAMPLE_RATE; j++) {
            temp += (double)rand() / RAND_MAX * TEMP_RANGE / SAMPLE_RATE;
            temp_data[i] = temp;
        }
    }

    // Print final temperature data
    printf("Final Temperature Data:\n");
    for (i = 0; i < NUM_SAMPLES; i++) {
        print_temp(temp_data[i]);
    }
    printf("\n");

    return 0;
}