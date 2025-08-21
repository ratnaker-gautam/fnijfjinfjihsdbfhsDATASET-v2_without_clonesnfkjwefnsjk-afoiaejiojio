//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define MAX_LENGTH 100
#define MIN_VALUE -100
#define MAX_VALUE 100

// Structure to store the data points
typedef struct {
    int x;
    int y;
} DataPoint;

// Function to generate random data points
void generateData(int numPoints) {
    int i;
    srand(time(NULL));
    for (i = 0; i < numPoints; i++) {
        DataPoint point;
        point.x = rand() % (MAX_VALUE - MIN_VALUE) + MIN_VALUE;
        point.y = rand() % (MAX_VALUE - MIN_VALUE) + MIN_VALUE;
        printf("Data point (%.2f, %.2f)\n", point.x, point.y);
    }
}

// Function to find the correlation between two variables
double calculateCorrelation(DataPoint* data, int numPoints) {
    int i, j;
    double sumX = 0, sumY = 0, sumXY = 0, sumX2 = 0, sumY2 = 0;
    for (i = 0; i < numPoints; i++) {
        sumX += data[i].x;
        sumY += data[i].y;
        sumXY += data[i].x * data[i].y;
        sumX2 += data[i].x * data[i].x;
        sumY2 += data[i].y * data[i].y;
    }
    double avgX = sumX / numPoints;
    double avgY = sumY / numPoints;
    double covXY = (sumXY - (avgX * avgY)) / (numPoints - 1);
    double stdX = sqrt(sumX2 / numPoints - avgX * avgX);
    double stdY = sqrt(sumY2 / numPoints - avgY * avgY);
    return covXY / stdX / stdY;
}

int main() {
    int numPoints = 100;
    DataPoint* data = malloc(numPoints * sizeof(DataPoint));
    generateData(numPoints);
    double correlation = calculateCorrelation(data, numPoints);
    printf("Correlation coefficient: %.2f\n", correlation);
    free(data);
    return 0;
}