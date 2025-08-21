//Falcon-180B DATASET v1.0 Category: Educational ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 1000 //size of the dataset

// function to generate random data
void generateData(int data[], int size) {
    srand(time(NULL)); // seed the random number generator with current time
    for (int i = 0; i < size; i++) {
        data[i] = rand() % 100; // generate random data between 0 and 99
    }
}

// function to calculate the mean of a dataset
double calculateMean(int data[], int size) {
    int sum = 0;
    for (int i = 0; i < size; i++) {
        sum += data[i]; // add up all the data points
    }
    return (double) sum / size; // return the mean
}

// function to calculate the variance of a dataset
double calculateVariance(int data[], int size) {
    double mean = calculateMean(data, size); // calculate the mean
    double sum = 0;
    for (int i = 0; i < size; i++) {
        sum += (data[i] - mean) * (data[i] - mean); // calculate the sum of squared differences from the mean
    }
    return sum / size; // return the variance
}

// function to calculate the standard deviation of a dataset
double calculateStdDev(int data[], int size) {
    return sqrt(calculateVariance(data, size)); // calculate the standard deviation using the variance
}

int main() {
    int data[SIZE];
    generateData(data, SIZE); // generate random data
    
    double mean = calculateMean(data, SIZE); // calculate the mean
    double variance = calculateVariance(data, SIZE); // calculate the variance
    double stdDev = calculateStdDev(data, SIZE); // calculate the standard deviation
    
    printf("Mean: %.2f\n", mean); // print the mean with 2 decimal places
    printf("Variance: %.2f\n", variance); // print the variance with 2 decimal places
    printf("Standard Deviation: %.2f\n", stdDev); // print the standard deviation with 2 decimal places
    
    return 0;
}