//LLAMA2-13B DATASET v1.0 Category: Math exercise ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_LENGTH 100
#define MIN_VALUE -100
#define MAX_VALUE 100

void calculate_mean(float *array, int size);
void calculate_standard_deviation(float *array, int size);
void print_array(float *array, int size);

int main() {
    float array[MAX_LENGTH];
    int i, size;

    // Generate a random array of integers
    for (i = 0; i < MAX_LENGTH; i++) {
        array[i] = (float)rand() / RAND_MAX;
    }

    // Calculate the mean and standard deviation of the array
    calculate_mean(array, MAX_LENGTH);
    calculate_standard_deviation(array, MAX_LENGTH);

    // Print the array and its statistics
    print_array(array, MAX_LENGTH);

    return 0;
}

void calculate_mean(float *array, int size) {
    int i;
    float sum = 0;

    for (i = 0; i < size; i++) {
        sum += array[i];
    }

    // Calculate the mean
    float mean = sum / size;

    // Print the mean
    printf("Mean: %f\n", mean);
}

void calculate_standard_deviation(float *array, int size) {
    int i;
    float sum = 0;
    float square_sum = 0;

    for (i = 0; i < size; i++) {
        sum += array[i];
        square_sum += (array[i] - sum) * (array[i] - sum);
    }

    // Calculate the standard deviation
    float standard_deviation = sqrt(square_sum / (size - 1));

    // Print the standard deviation
    printf("Standard Deviation: %f\n", standard_deviation);
}

void print_array(float *array, int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("%.2f ", array[i]);
    }

    printf("\n");
}