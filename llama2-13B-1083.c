//LLAMA2-13B DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LEN 100
#define MIN_LEN 1
#define DEGREE 3

// Function to generate random data
void generate_data(int *arr, int size) {
    int i, j;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            arr[i * size + j] = (rand() % 100) - 50;
        }
    }
}

// Function to calculate the correlation coefficient
double calculate_correlation(int *arr1, int *arr2, int size) {
    int i, j;
    double sum1 = 0, sum2 = 0, sum3 = 0, sum4 = 0;
    for (i = 0; i < size; i++) {
        for (j = 0; j < size; j++) {
            sum1 += arr1[i * size + j] * arr2[i * size + j];
            sum2 += arr1[i * size + j] * arr1[i * size + j];
            sum3 += arr2[i * size + j] * arr2[i * size + j];
            sum4 += arr1[i * size + j] * arr2[i * size + j];
        }
    }
    double covariance = (sum3 - sum1 * sum2 / size) / (size - 1);
    double correlation = covariance / (sqrt(sum2) * sqrt(sum3));
    return correlation;
}

int main() {
    int arr1[MAX_LEN][MAX_LEN], arr2[MAX_LEN][MAX_LEN], i, j;
    int size = MAX_LEN;

    // Generate random data
    generate_data(arr1, size);
    generate_data(arr2, size);

    // Calculate correlation coefficient
    double correlation = calculate_correlation(arr1, arr2, size);

    // Print the result
    printf("Correlation coefficient: %f\n", correlation);

    return 0;
}