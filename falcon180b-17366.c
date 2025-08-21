//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_DATA 100000

int main() {
    int i;
    double data[MAX_DATA];
    double mean = 0;
    double variance = 0;
    double std_dev = 0;
    double skewness = 0;
    double kurtosis = 0;

    // Generate random data
    srand(time(NULL));
    for (i = 0; i < MAX_DATA; i++) {
        data[i] = rand() % 100;
    }

    // Calculate mean
    for (i = 0; i < MAX_DATA; i++) {
        mean += data[i];
    }
    mean /= MAX_DATA;

    // Calculate variance
    for (i = 0; i < MAX_DATA; i++) {
        variance += pow(data[i] - mean, 2);
    }
    variance /= MAX_DATA;

    // Calculate standard deviation
    std_dev = sqrt(variance);

    // Calculate skewness
    for (i = 0; i < MAX_DATA; i++) {
        skewness += pow(data[i] - mean, 3);
    }
    skewness /= (MAX_DATA * std_dev * std_dev * std_dev);

    // Calculate kurtosis
    for (i = 0; i < MAX_DATA; i++) {
        kurtosis += pow(data[i] - mean, 4);
    }
    kurtosis /= (MAX_DATA * std_dev * std_dev * std_dev * std_dev);

    printf("Mean: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard Deviation: %.2f\n", std_dev);
    printf("Skewness: %.2f\n", skewness);
    printf("Kurtosis: %.2f\n", kurtosis);

    return 0;
}