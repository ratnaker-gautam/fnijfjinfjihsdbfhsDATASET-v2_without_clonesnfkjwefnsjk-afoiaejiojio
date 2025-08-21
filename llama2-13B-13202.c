//LLAMA2-13B DATASET v1.0 Category: Game ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define N 1000
#define M 50

// Statistical functions
double mean(double arr[], int n);
double median(double arr[], int n);
double mode(double arr[], int n);
double variance(double arr[], int n);
double standard_deviation(double arr[], int n);

int main() {
    double arr[N];
    int i;

    // Generate random data
    for (i = 0; i < N; i++) {
        arr[i] = (double)rand() / RAND_MAX;
    }

    // Calculate statistical values
    double mean_val = mean(arr, N);
    double median_val = median(arr, N);
    double mode_val = mode(arr, N);
    double variance_val = variance(arr, N);
    double standard_dev_val = standard_deviation(arr, N);

    // Print results
    printf("Mean: %f\n", mean_val);
    printf("Median: %f\n", median_val);
    printf("Mode: %f\n", mode_val);
    printf("Variance: %f\n", variance_val);
    printf("Standard Deviation: %f\n", standard_dev_val);

    return 0;
}

// Statistical functions
double mean(double arr[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += arr[i];
    }
    return sum / n;
}

double median(double arr[], int n) {
    int mid = n / 2;
    if (n % 2 == 0) {
        return (arr[mid] + arr[mid - 1]) / 2;
    } else {
        return arr[mid];
    }
}

double mode(double arr[], int n) {
    int max_idx = -1;
    double max_val = -1;
    for (int i = 0; i < n; i++) {
        if (arr[i] > max_val) {
            max_idx = i;
            max_val = arr[i];
        }
    }
    return max_val;
}

double variance(double arr[], int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += (arr[i] - mean(arr, n)) * (arr[i] - mean(arr, n));
    }
    return sum / (n - 1);
}

double standard_deviation(double arr[], int n) {
    return sqrt(variance(arr, n));
}