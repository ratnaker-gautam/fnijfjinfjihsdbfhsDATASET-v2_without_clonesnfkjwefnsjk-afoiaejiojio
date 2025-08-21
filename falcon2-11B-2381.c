//Falcon2-11B DATASET v1.0 Category: Math exercise ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

int main(int argc, char *argv[]) {
    int i, j, n;
    double sum, avg, max, min;
    float rand_num;

    printf("This program calculates the sum, average, maximum, and minimum of ");
    printf("a series of random numbers between 1 and 100.\n\n");

    // Generate a series of random numbers between 1 and 100
    for (i = 0; i < 100; i++) {
        rand_num = (float)rand() / RAND_MAX;
        if (rand_num <= 50) {
            printf("%d, ", rand_num);
        } else {
            printf("%d ", rand_num);
        }
    }
    printf("\n");

    // Calculate the sum of the series
    sum = 0.0;
    for (i = 0; i < 100; i++) {
        sum += rand_num;
    }
    printf("Sum of the series: %f\n", sum);

    // Calculate the average of the series
    avg = sum / 100.0;
    printf("Average of the series: %f\n", avg);

    // Calculate the maximum of the series
    max = 0.0;
    for (i = 0; i < 100; i++) {
        if (rand_num > max) {
            max = rand_num;
        }
    }
    printf("Maximum of the series: %f\n", max);

    // Calculate the minimum of the series
    min = 100.0;
    for (i = 0; i < 100; i++) {
        if (rand_num < min) {
            min = rand_num;
        }
    }
    printf("Minimum of the series: %f\n", min);

    return 0;
}