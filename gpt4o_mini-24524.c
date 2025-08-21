//GPT-4o-mini DATASET v1.0 Category: Data mining ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_DIMENSIONS 10

typedef struct {
    double coordinates[MAX_DIMENSIONS];
    int dimension;
} DataPoint;

// Function prototypes
void generateRandomData(DataPoint data[], int numPoints, int dimensions);
void displayData(DataPoint data[], int numPoints);
double euclideanDistance(DataPoint a, DataPoint b);
void kMeansClustering(DataPoint data[], int numPoints, int dimensions, int k);
void initializeCentroids(DataPoint centroids[], DataPoint data[], int k, int numPoints);
void assignClusters(DataPoint data[], DataPoint centroids[], int clusters[], int numPoints, int k);
void updateCentroids(DataPoint data[], DataPoint centroids[], int clusters[], int numPoints, int k);
int calculateNewCentroid(DataPoint data[], DataPoint centroid, int clusters[], int numPoints, int clusterId);

int main() {
    int numPoints, dimensions, k;
    DataPoint data[MAX_DATA_POINTS];

    printf("Enter the number of data points (max %d): ", MAX_DATA_POINTS);
    scanf("%d", &numPoints);
    
    printf("Enter the number of dimensions (max %d): ", MAX_DIMENSIONS);
    scanf("%d", &dimensions);
    
    if (numPoints > MAX_DATA_POINTS || dimensions > MAX_DIMENSIONS) {
        printf("Exceeded maximum limit for data points or dimensions.\n");
        return 1;
    }
    
    printf("Enter the number of clusters (k): ");
    scanf("%d", &k);
    
    // Generate random data points
    generateRandomData(data, numPoints, dimensions);
    printf("Generated Data Points:\n");
    displayData(data, numPoints);
    
    // Perform k-means clustering
    kMeansClustering(data, numPoints, dimensions, k);
    
    return 0;
}

void generateRandomData(DataPoint data[], int numPoints, int dimensions) {
    for (int i = 0; i < numPoints; i++) {
        data[i].dimension = dimensions;
        for (int j = 0; j < dimensions; j++) {
            data[i].coordinates[j] = (double)(rand() % 100) + (rand() % 100) / 100.0; // Random value between 0 and 100
        }
    }
}

void displayData(DataPoint data[], int numPoints) {
    for (int i = 0; i < numPoints; i++) {
        printf("Data Point %d: (", i);
        for (int j = 0; j < data[i].dimension; j++) {
            printf("%lf", data[i].coordinates[j]);
            if (j < data[i].dimension - 1) {
                printf(", ");
            }
        }
        printf(")\n");
    }
}

double euclideanDistance(DataPoint a, DataPoint b) {
    double sum = 0.0;
    for (int i = 0; i < a.dimension; i++) {
        sum += pow(a.coordinates[i] - b.coordinates[i], 2);
    }
    return sqrt(sum);
}

void kMeansClustering(DataPoint data[], int numPoints, int dimensions, int k) {
    DataPoint centroids[k];
    int clusters[numPoints];
    
    initializeCentroids(centroids, data, k, numPoints);
    
    int iterations = 0;
    int changed = 1;
    
    while (changed) {
        changed = 0;
        assignClusters(data, centroids, clusters, numPoints, k);
        
        for (int i = 0; i < k; i++) {
            DataPoint oldCentroid = centroids[i];
            updateCentroids(data, centroids, clusters, numPoints, k);
            if (euclideanDistance(oldCentroid, centroids[i]) > 1e-5) {
                changed = 1;
            }
        }
        
        printf("Iteration %d completed. Centroids updated.\n", ++iterations);
    }
    
    printf("Final Centroids:\n");
    for (int i = 0; i < k; i++) {
        printf("Centroid %d: (", i);
        for (int j = 0; j < centroids[i].dimension; j++) {
            printf("%lf", centroids[i].coordinates[j]);
            if (j < centroids[i].dimension - 1) {
                printf(", ");
            }
        }
        printf(")\n");
    }
}

void initializeCentroids(DataPoint centroids[], DataPoint data[], int k, int numPoints) {
    for (int i = 0; i < k; i++) {
        centroids[i] = data[i]; // Simple initialization with the first k data points
    }
}

void assignClusters(DataPoint data[], DataPoint centroids[], int clusters[], int numPoints, int k) {
    for (int i = 0; i < numPoints; i++) {
        double minDistance = euclideanDistance(data[i], centroids[0]);
        clusters[i] = 0;
        for (int j = 1; j < k; j++) {
            double distance = euclideanDistance(data[i], centroids[j]);
            if (distance < minDistance) {
                minDistance = distance;
                clusters[i] = j;
            }
        }
    }
}

void updateCentroids(DataPoint data[], DataPoint centroids[], int clusters[], int numPoints, int k) {
    int count[k];
    for (int i = 0; i < k; i++) {
        centroids[i].dimension = data[0].dimension; // Reset dimensions
        for (int j = 0; j < centroids[i].dimension; j++) {
            centroids[i].coordinates[j] = 0.0;
        }
        count[i] = 0;
    }
    
    for (int i = 0; i < numPoints; i++) {
        int clusterId = clusters[i];
        for (int j = 0; j < centroids[clusterId].dimension; j++) {
            centroids[clusterId].coordinates[j] += data[i].coordinates[j];
        }
        count[clusterId]++;
    }
    
    for (int i = 0; i < k; i++) {
        if (count[i] != 0) {
            for (int j = 0; j < centroids[i].dimension; j++) {
                centroids[i].coordinates[j] /= count[i];
            }
        }
    }
}