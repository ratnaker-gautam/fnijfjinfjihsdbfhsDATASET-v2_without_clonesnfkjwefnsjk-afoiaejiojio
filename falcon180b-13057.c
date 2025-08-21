//Falcon-180B DATASET v1.0 Category: Arithmetic ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DATA_POINTS 10000
#define MIN_VALUE 1
#define MAX_VALUE 100

int main()
{
    int i, j, n;
    double data_points[MAX_DATA_POINTS];
    double mean = 0.0;
    double variance = 0.0;
    double standard_deviation = 0.0;
    double skewness = 0.0;
    double kurtosis = 0.0;

    // Generate random data points
    srand(time(NULL));
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        data_points[i] = MIN_VALUE + (double)rand() / RAND_MAX * (MAX_VALUE - MIN_VALUE);
    }

    // Calculate mean
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        mean += data_points[i];
    }
    mean /= MAX_DATA_POINTS;

    // Calculate variance
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        variance += pow(data_points[i] - mean, 2.0);
    }
    variance /= MAX_DATA_POINTS;

    // Calculate standard deviation
    standard_deviation = sqrt(variance);

    // Calculate skewness
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        skewness += pow((data_points[i] - mean) / standard_deviation, 3.0);
    }
    skewness /= MAX_DATA_POINTS;

    // Calculate kurtosis
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        kurtosis += pow((data_points[i] - mean) / standard_deviation, 4.0);
    }
    kurtosis /= MAX_DATA_POINTS;

    // Print results
    printf("Mean: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", standard_deviation);
    printf("Skewness: %.2f\n", skewness);
    printf("Kurtosis: %.2f\n", kurtosis);

    return 0;
}