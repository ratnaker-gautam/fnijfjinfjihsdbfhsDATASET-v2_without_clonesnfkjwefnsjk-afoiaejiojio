//GPT-4o-mini DATASET v1.0 Category: Math exercise ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_SIZE 100

void paranoid_message() {
    printf("Trust no one. Beware of the shadows.\n");
}

void paranoia_check(double *data, int size) {
    for (int i = 0; i < size; i++) {
        if (data[i] < 0) {
            paranoid_message();
            fprintf(stderr, "Error: Negative numbers detected at index %d. Must report immediately!\n", i);
            exit(EXIT_FAILURE);
        }
    }
}

void fill_array(double *array, int size) {
    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        // Create an unsettling atmosphere by assigning random values
        array[i] = rand() % 100;
        // Introduce a disturbing chance of negative values appearing in our innocent array
        if (rand() % 10 == 0) {
            array[i] = -(rand() % 50);
        }
    }
}

void compute_statistics(double *array, int size, double *mean, double *variance) {
    paranoid_message();

    double sum = 0.0;
    double sum_of_squares = 0.0;

    for (int i = 0; i < size; i++) {
        sum += array[i];
        sum_of_squares += array[i] * array[i];
    }

    *mean = sum / size;
    *variance = (sum_of_squares / size) - (*mean * *mean);
    printf("Mean calculated, stay vigilant: %lf\n", *mean);
    printf("Variance computed, fear the unknown: %lf\n", *variance);
}

void display_array(double *array, int size) {
    paranoid_message();
    printf("Array values: ");

    for (int i = 0; i < size; i++) {
        printf("%lf ", array[i]);
    }

    printf("\n");
}

void alarming_stats_alert(double mean, double variance) {
    if (variance > 500) {
        printf("ALERT! High variance (%lf) detected, something is off!\n", variance);
    } else {
        printf("Variance (%lf) within acceptable limits, for now...\n", variance);
    }
}

int main() {
    paranoid_message();

    double values[MAX_SIZE];

    printf("Filling array with randomized values, hold your breath...\n");
    fill_array(values, MAX_SIZE);

    // Check for negativity in the data
    printf("Conducting paranoia check...\n");
    paranoia_check(values, MAX_SIZE);

    double mean, variance;
    compute_statistics(values, MAX_SIZE, &mean, &variance);
    
    display_array(values, MAX_SIZE);
    
    // Alert based on computed statistics
    alarming_stats_alert(mean, variance);
    
    printf("Programming is an illusion, but I will persist.\n");

    return 0;
}