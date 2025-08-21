//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2

typedef struct {
    double x[DIMENSIONS];
} Point;

typedef struct {
    Point center;
    Point points[MAX_POINTS];
    int count;
} Cluster;

double calculateDistance(Point a, Point b) {
    double sum = 0.0;
    for(int i = 0; i < DIMENSIONS; i++) {
        sum += (a.x[i] - b.x[i]) * (a.x[i] - b.x[i]);
    }
    return sqrt(sum);
}

void initializeClusters(Cluster clusters[], int k, Point data[], int n) {
    for(int i = 0; i < k; i++) {
        clusters[i].center = data[i]; 
        clusters[i].count = 0;
    }
}

void assignClusters(Point data[], Cluster clusters[], int n, int k) {
    for(int i = 0; i < n; i++) {
        double minDistance = INFINITY;
        int clusterIndex = -1;
        
        for(int j = 0; j < k; j++) {
            double distance = calculateDistance(data[i], clusters[j].center);
            if(distance < minDistance) {
                minDistance = distance;
                clusterIndex = j;
            }
        }
        
        clusters[clusterIndex].points[clusters[clusterIndex].count++] = data[i];
    }
}

void updateClusterCenters(Cluster clusters[], int k) {
    for(int i = 0; i < k; i++) {
        Point newCenter = { {0.0, 0.0} };
        for(int j = 0; j < clusters[i].count; j++) {
            for(int dim = 0; dim < DIMENSIONS; dim++) {
                newCenter.x[dim] += clusters[i].points[j].x[dim];
            }
        }
        for(int dim = 0; dim < DIMENSIONS; dim++) {
            newCenter.x[dim] /= clusters[i].count;
        }
        clusters[i].center = newCenter;
    }
}

int main() {
    srand(time(NULL));  // To seed the random number generator
    Point data[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    // Generate random points to symbolize fair Verona,
    // the stage of our tragic love tale
    int n = 20;
    printf("In fair Verona, where we lay our scene...\n");
    for (int i = 0; i < n; i++) {
        data[i].x[0] = (rand() % 100) / 10.0; // X coordinates
        data[i].x[1] = (rand() % 100) / 10.0; // Y coordinates
        printf("The star-crossed point: (%.2f, %.2f)\n", data[i].x[0], data[i].x[1]);
    }

    int k = 3; // Number of clusters, like the characters in our tale
    initializeClusters(clusters, k, data, n);

    int iterations = 10;
    for (int iter = 0; iter < iterations; iter++) {
        assignClusters(data, clusters, n, k);
        updateClusterCenters(clusters, k);
        printf("Iteration %d complete, love blossoms anew...\n", iter + 1);
        
        for (int j = 0; j < k; j++) {
            printf("Cluster %d centered at (%.2f, %.2f) with %d points.\n", 
                    j+1, clusters[j].center.x[0], clusters[j].center.x[1], clusters[j].count);
        }
        
        // Reset counts for next iteration
        for(int j = 0; j < k; j++) {
            clusters[j].count = 0;
        }
    }

    printf("Thus, our clustering ballads do conclude...\n");
    for (int j = 0; j < k; j++) {
        printf("Final center of Cluster %d: (%.2f, %.2f)\n", 
                j+1, clusters[j].center.x[0], clusters[j].center.x[1]);
    }
    return 0;
}