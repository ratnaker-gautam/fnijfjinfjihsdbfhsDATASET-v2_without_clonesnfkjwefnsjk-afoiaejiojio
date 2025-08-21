//Falcon-180B DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DATA_POINTS 100

int main() {
    int i;
    double data[MAX_DATA_POINTS];
    double sum = 0.0;
    double average = 0.0;
    double deviation = 0.0;
    double variance = 0.0;
    double standard_deviation = 0.0;

    // generate random data points
    srand(time(NULL));
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        data[i] = rand() % 100;
    }

    // calculate sum
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        sum += data[i];
    }

    // calculate average
    average = sum / MAX_DATA_POINTS;

    // calculate deviation
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        deviation += pow(data[i] - average, 2);
    }

    // calculate variance
    variance = deviation / MAX_DATA_POINTS;

    // calculate standard deviation
    standard_deviation = sqrt(variance);

    // print results
    printf("Data points:\n");
    for (i = 0; i < MAX_DATA_POINTS; i++) {
        printf("%d ", data[i]);
    }
    printf("\n");

    printf("Sum: %f\n", sum);
    printf("Average: %f\n", average);
    printf("Deviation: %f\n", deviation);
    printf("Variance: %f\n", variance);
    printf("Standard deviation: %f\n", standard_deviation);

    return 0;
}