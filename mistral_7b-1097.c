//MISTRAL-7B DATASET v1.0 Category: Math exercise ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define N 100

void generateRandomNumbers(float *arr1, float *arr2) {
    srand(time(NULL));
    for (int i = 0; i < N; i++) {
        arr1[i] = (float)rand() / RAND_MAX * 10;
        arr2[i] = (float)rand() / RAND_MAX * 15 + 5;
    }
}

float mean(float *arr, int size) {
    float sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += arr[i];
    }
    return sum / size;
}

float variance(float *arr, int size) {
    float meanVal = mean(arr, size);
    float sum = 0.0;
    for (int i = 0; i < size; i++) {
        sum += pow(arr[i] - meanVal, 2);
    }
    return sum / (size - 1);
}

float standardDeviation(float *arr, int size) {
    return sqrt(variance(arr, size));
}

float pearsonCorrelation(float *arr1, float *arr2, int size) {
    float mean1 = mean(arr1, size);
    float mean2 = mean(arr2, size);
    float sum1 = 0.0, sum2 = 0.0, sum1Sq = 0.0, sum2Sq = 0.0, pSum = 0.0;

    for (int i = 0; i < size; i++) {
        sum1 += arr1[i];
        sum2 += arr2[i];
        sum1Sq += pow(arr1[i] - mean1, 2);
        sum2Sq += pow(arr2[i] - mean2, 2);
        pSum += (arr1[i] - mean1) * (arr2[i] - mean2);
    }

    return pSum / (sqrt(sum1Sq * (size - 1)) * sqrt(sum2Sq * (size - 1)));
}

int main() {
    float arr1[N], arr2[N];
    float mean1, mean2, stdDev1, stdDev2, correlation;

    generateRandomNumbers(arr1, arr2);

    mean1 = mean(arr1, N);
    mean2 = mean(arr2, N);

    stdDev1 = standardDeviation(arr1, N);
    stdDev2 = standardDeviation(arr2, N);

    correlation = pearsonCorrelation(arr1, arr2, N);

    printf("Set 1 Mean: %.2f, Standard Deviation: %.2f\n", mean1, stdDev1);
    printf("Set 2 Mean: %.2f, Standard Deviation: %.2f\n", mean2, stdDev2);
    printf("Correlation: %.4f\n", correlation);

    return 0;
}