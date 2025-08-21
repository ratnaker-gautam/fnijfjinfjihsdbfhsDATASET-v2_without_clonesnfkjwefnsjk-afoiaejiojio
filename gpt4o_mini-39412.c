//GPT-4o-mini DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to calculate the mean of an array
double calculate_mean(double data[], int n) {
    double sum = 0.0;
    for (int i = 0; i < n; i++) {
        sum += data[i];
    }
    return sum / n;
}

// Function to calculate the variance of an array
double calculate_variance(double data[], int n, double mean) {
    double variance = 0.0;
    for (int i = 0; i < n; i++) {
        variance += pow(data[i] - mean, 2);
    }
    return variance / n;
}

// Function to calculate the standard deviation
double calculate_standard_deviation(double variance) {
    return sqrt(variance);
}

// Function to calculate the median of an array
double calculate_median(double data[], int n) {
    // Sorting the data array
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            if (data[i] > data[j]) {
                double temp = data[i];
                data[i] = data[j];
                data[j] = temp;
            }
        }
    }
    
    if (n % 2 == 0) {
        return (data[n / 2 - 1] + data[n / 2]) / 2;
    } else {
        return data[n / 2];
    }
}

// Function to calculate the skewness of an array
double calculate_skewness(double data[], int n, double mean, double std_dev) {
    double skewness = 0.0;
    for (int i = 0; i < n; i++) {
        skewness += pow(data[i] - mean, 3);
    }
    skewness /= n * pow(std_dev, 3);
    return skewness;
}

// Function to calculate the kurtosis of an array
double calculate_kurtosis(double data[], int n, double mean, double std_dev) {
    double kurtosis = 0.0;
    for (int i = 0; i < n; i++) {
        kurtosis += pow(data[i] - mean, 4);
    }
    kurtosis /= n * pow(std_dev, 4);
    return kurtosis - 3; // Excess kurtosis
}

// Main function
int main() {
    int n;

    // Input the number of data points
    printf("Enter the number of data points: ");
    scanf("%d", &n);

    // Allocate memory for data points
    double *data = (double *)malloc(n * sizeof(double));
    if (data == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        return EXIT_FAILURE;
    }

    // Input data points
    printf("Enter the data points:\n");
    for (int i = 0; i < n; i++) {
        scanf("%lf", &data[i]);
    }

    // Calculate mean
    double mean = calculate_mean(data, n);
    printf("Mean: %.2lf\n", mean);

    // Calculate variance
    double variance = calculate_variance(data, n, mean);
    printf("Variance: %.2lf\n", variance);

    // Calculate standard deviation
    double std_dev = calculate_standard_deviation(variance);
    printf("Standard Deviation: %.2lf\n", std_dev);

    // Calculate median
    double median = calculate_median(data, n);
    printf("Median: %.2lf\n", median);

    // Calculate skewness
    double skewness = calculate_skewness(data, n, mean, std_dev);
    printf("Skewness: %.2lf\n", skewness);

    // Calculate kurtosis
    double kurtosis = calculate_kurtosis(data, n, mean, std_dev);
    printf("Kurtosis: %.2lf\n", kurtosis);

    // Free allocated memory
    free(data);
    
    return EXIT_SUCCESS;
}