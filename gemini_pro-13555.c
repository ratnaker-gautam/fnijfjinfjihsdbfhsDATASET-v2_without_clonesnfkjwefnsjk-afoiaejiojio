//GEMINI-pro DATASET v1.0 Category: Greedy Algorithms ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// A structure to represent a data point
typedef struct {
    double x;
    double y;
} DataPoint;

// A function to compare two data points by their x-coordinates
int compareDataPoints(const void *a, const void *b) {
    DataPoint *p1 = (DataPoint *)a;
    DataPoint *p2 = (DataPoint *)b;
    return p1->x - p2->x;
}

// A function to find the mean of a set of data points
double mean(DataPoint *data, int n) {
    double sum = 0;
    for (int i = 0; i < n; i++) {
        sum += data[i].y;
    }
    return sum / n;
}

// A function to find the variance of a set of data points
double variance(DataPoint *data, int n) {
    double sum = 0;
    double mean_ = mean(data, n);
    for (int i = 0; i < n; i++) {
        sum += pow(data[i].y - mean_, 2);
    }
    return sum / n;
}

// A function to find the standard deviation of a set of data points
double standardDeviation(DataPoint *data, int n) {
    return sqrt(variance(data, n));
}

// A function to find the median of a set of data points
double median(DataPoint *data, int n) {
    qsort(data, n, sizeof(DataPoint), compareDataPoints);
    if (n % 2 == 0) {
        return (data[n / 2].y + data[n / 2 - 1].y) / 2;
    } else {
        return data[n / 2].y;
    }
}

// A function to find the mode of a set of data points
double mode(DataPoint *data, int n) {
    double maxCount = 0;
    double mode = 0;
    for (int i = 0; i < n; i++) {
        double count = 0;
        for (int j = 0; j < n; j++) {
            if (data[i].y == data[j].y) {
                count++;
            }
        }
        if (count > maxCount) {
            maxCount = count;
            mode = data[i].y;
        }
    }
    return mode;
}

// A function to print the statistical summary of a set of data points
void printSummary(DataPoint *data, int n) {
    printf("Mean: %.2f\n", mean(data, n));
    printf("Variance: %.2f\n", variance(data, n));
    printf("Standard deviation: %.2f\n", standardDeviation(data, n));
    printf("Median: %.2f\n", median(data, n));
    printf("Mode: %.2f\n", mode(data, n));
}

int main() {
    // Create a set of data points
    DataPoint data[] = {
        {1, 2},
        {3, 4},
        {5, 6},
        {7, 8},
        {9, 10}
    };

    // Print the statistical summary of the data points
    printSummary(data, 5);

    return 0;
}