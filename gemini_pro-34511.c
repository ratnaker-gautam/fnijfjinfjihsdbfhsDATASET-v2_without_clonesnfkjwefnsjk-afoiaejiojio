//GEMINI-pro DATASET v1.0 Category: Geometric algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Calculate the mean of a list of numbers
double mean(double *data, int size) {
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i];
    }
    return sum / size;
}

// Calculate the standard deviation of a list of numbers
double stddev(double *data, int size) {
    double mean_value = mean(data, size);
    double sum_of_squares = 0;
    for (int i = 0; i < size; i++) {
        sum_of_squares += pow(data[i] - mean_value, 2);
    }
    return sqrt(sum_of_squares / (size - 1));
}

// Calculate the covariance of two lists of numbers
double covariance(double *data1, double *data2, int size) {
    double mean_data1 = mean(data1, size);
    double mean_data2 = mean(data2, size);
    double sum_of_products = 0;
    for (int i = 0; i < size; i++) {
        sum_of_products += (data1[i] - mean_data1) * (data2[i] - mean_data2);
    }
    return sum_of_products / (size - 1);
}

// Calculate the correlation coefficient of two lists of numbers
double correlation(double *data1, double *data2, int size) {
    double cov = covariance(data1, data2, size);
    double stddev_data1 = stddev(data1, size);
    double stddev_data2 = stddev(data2, size);
    return cov / (stddev_data1 * stddev_data2);
}

int main() {
    // Define two lists of numbers
    double data1[] = {1, 2, 3, 4, 5};
    double data2[] = {1, 2, 3, 4, 5};
    int size = 5;

    // Calculate the mean, standard deviation, covariance, and correlation coefficient of the lists
    double mean_data1 = mean(data1, size);
    double mean_data2 = mean(data2, size);
    double stddev_data1 = stddev(data1, size);
    double stddev_data2 = stddev(data2, size);
    double cov = covariance(data1, data2, size);
    double corr = correlation(data1, data2, size);

    // Print the results
    printf("Mean of data1: %.2f\n", mean_data1);
    printf("Mean of data2: %.2f\n", mean_data2);
    printf("Standard deviation of data1: %.2f\n", stddev_data1);
    printf("Standard deviation of data2: %.2f\n", stddev_data2);
    printf("Covariance of data1 and data2: %.2f\n", cov);
    printf("Correlation coefficient of data1 and data2: %.2f\n", corr);

    return 0;
}