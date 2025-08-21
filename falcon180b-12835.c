//Falcon-180B DATASET v1.0 Category: Math exercise ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_SIZE 1000

int main() {
    int size;
    int *array;
    int sum = 0;
    double mean = 0.0;
    double variance = 0.0;
    double standard_deviation = 0.0;
    double skewness = 0.0;
    double kurtosis = 0.0;

    printf("Enter the size of the array (maximum %d): ", MAX_SIZE);
    scanf("%d", &size);

    if (size <= 0 || size > MAX_SIZE) {
        printf("Invalid size.\n");
        return 1;
    }

    array = (int *) malloc(size * sizeof(int));

    if (array == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    srand(time(NULL));

    for (int i = 0; i < size; i++) {
        array[i] = rand() % 100;
    }

    for (int i = 0; i < size; i++) {
        sum += array[i];
    }

    mean = (double) sum / size;

    for (int i = 0; i < size; i++) {
        variance += pow((array[i] - mean), 2);
    }

    variance = variance / size;

    for (int i = 0; i < size; i++) {
        standard_deviation += pow((array[i] - mean), 2);
    }

    standard_deviation = sqrt(standard_deviation / size);

    for (int i = 0; i < size; i++) {
        skewness += pow((array[i] - mean), 3);
    }

    skewness = skewness / size;

    for (int i = 0; i < size; i++) {
        kurtosis += pow((array[i] - mean), 4);
    }

    kurtosis = kurtosis / size;

    printf("Mean: %.2f\n", mean);
    printf("Variance: %.2f\n", variance);
    printf("Standard deviation: %.2f\n", standard_deviation);
    printf("Skewness: %.2f\n", skewness);
    printf("Kurtosis: %.2f\n", kurtosis);

    free(array);

    return 0;
}