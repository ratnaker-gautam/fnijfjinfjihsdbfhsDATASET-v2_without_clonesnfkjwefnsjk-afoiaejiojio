//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_FEATURES 5

typedef struct {
    double features[MAX_FEATURES];
    int label;
} DataPoint;

DataPoint dataset[MAX_DATA_POINTS];
int dataCount = 0;

void addDataPoint(double features[], int label) {
    if (dataCount < MAX_DATA_POINTS) {
        for (int i = 0; i < MAX_FEATURES; ++i) {
            dataset[dataCount].features[i] = features[i];
        }
        dataset[dataCount].label = label;
        dataCount++;
    } else {
        printf("Max data points reached!\n");
    }
}

void printDataset() {
    printf("DataSet:\n");
    for (int i = 0; i < dataCount; i++) {
        printf("DataPoint %d: [ ", i);
        for (int j = 0; j < MAX_FEATURES; j++) {
            printf("%lf ", dataset[i].features[j]);
        }
        printf("] Label: %d\n", dataset[i].label);
    }
}

double calculateSimilarity(DataPoint a, DataPoint b) {
    double sum = 0;
    for (int i = 0; i < MAX_FEATURES; ++i) {
        sum += pow(a.features[i] - b.features[i], 2);
    }
    return sqrt(sum);
}

void classifyDataPoint(DataPoint newPoint) {
    int k = 3; // Number of nearest neighbors
    double distances[MAX_DATA_POINTS];
    
    for (int i = 0; i < dataCount; i++) {
        distances[i] = calculateSimilarity(newPoint, dataset[i]);
    }
    
    int nearestNeighbors[k];
    for (int i = 0; i < k; ++i) {
        nearestNeighbors[i] = -1;
    }
    
    for (int i = 0; i < k; ++i) {
        double minDist = INFINITY;
        int minIndex = -1;
        for (int j = 0; j < dataCount; j++) {
            if (distances[j] < minDist) {
                minDist = distances[j];
                minIndex = j;
            }
        }
        nearestNeighbors[i] = minIndex;
        distances[minIndex] = INFINITY; // Exclude from the next search
    }

    // Vote for the most common label among nearest neighbors
    int countLabels[10] = {0}; // Assuming labels range from 0 to 9
    for (int i = 0; i < k; ++i) {
        if (nearestNeighbors[i] != -1) {
            countLabels[dataset[nearestNeighbors[i]].label]++;
        }
    }

    int majorityLabel = 0;
    int maxCount = countLabels[0];
    for (int i = 1; i < 10; i++) {
        if (countLabels[i] > maxCount) {
            maxCount = countLabels[i];
            majorityLabel = i;
        }
    }

    printf("Predicted label for new data point: %d\n", majorityLabel);
}

int main() {
    double features1[] = {1.0, 2.0, 3.0, 4.0, 5.0};
    double features2[] = {1.5, 2.5, 3.5, 4.5, 5.5};
    double features3[] = {5.0, 4.0, 3.0, 2.0, 1.0};
    double features4[] = {6.0, 7.0, 8.0, 9.0, 0.0};
    
    addDataPoint(features1, 0);
    addDataPoint(features2, 0);
    addDataPoint(features3, 1);
    addDataPoint(features4, 1);

    printDataset();

    // New data point to classify
    DataPoint newPoint = { .features = {2.0, 3.0, 4.0, 5.0, 6.0}, .label = -1 };
    classifyDataPoint(newPoint);

    return 0;
}