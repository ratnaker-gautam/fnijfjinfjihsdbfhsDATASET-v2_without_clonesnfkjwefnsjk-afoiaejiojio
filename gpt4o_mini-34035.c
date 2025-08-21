//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define THRESHOLD 1.5 // Distance threshold for clustering

typedef struct {
    double x;
    double y;
} Point;

typedef struct {
    Point points[MAX_POINTS];
    int count;
} Cluster;

void addPointToCluster(Cluster *cluster, Point point) {
    if (cluster->count < MAX_POINTS) {
        cluster->points[cluster->count++] = point;
    }
}

double calculateDistance(Point a, Point b) {
    return sqrt(pow(a.x - b.x, 2) + pow(a.y - b.y, 2));
}

int arePointsInSameCluster(Point *points, int index, Cluster *cluster) {
    for (int i = 0; i < cluster->count; i++) {
        if (calculateDistance(points[index], cluster->points[i]) <= THRESHOLD) {
            return 1; // Points are in the same cluster
        }
    }
    return 0; // Points are not in the same cluster
}

void recursiveClustering(Point *points, int size, Cluster *cluster, int index) {
    if (index >= size) {
        return; // Base case, end of point list
    }
    
    // Check if the current point can belong to any existing cluster
    if (!arePointsInSameCluster(points, index, cluster)) {
        // If not, we start a new cluster
        printf("Creating new cluster and adding point (%.2f, %.2f)\n", points[index].x, points[index].y);
        Cluster newCluster = {.count = 0};
        addPointToCluster(&newCluster, points[index]);
        
        for (int i = index + 1; i < size; i++) {
            if (calculateDistance(points[i], points[index]) <= THRESHOLD) {
                addPointToCluster(&newCluster, points[i]);
            }
        }
        
        // Print the newly created cluster
        printf("Cluster created with points:\n");
        for (int j = 0; j < newCluster.count; j++) {
            printf("(%.2f, %.2f) ", newCluster.points[j].x, newCluster.points[j].y);
        }
        printf("\n");
        
    } else {
        printf("Point (%.2f, %.2f) is close to an existing cluster.\n", points[index].x, points[index].y);
    }
    
    // Recursive call for the next point
    recursiveClustering(points, size, cluster, index + 1);
}

int main() {
    Point points[MAX_POINTS] = {
        {1.0, 2.0}, {1.2, 1.9}, {2.0, 2.5}, 
        {8.0, 8.0}, {8.1, 8.2}, {25.0, 30.0}, 
        {24.9, 29.9}, {25.1, 30.1}, {1.1, 2.1}
    };
    
    int num_points = 9; // Number of points to cluster
    Cluster mainCluster = {.count = 0}; // Main cluster to initiate recursive clustering

    // Start recursive clustering
    recursiveClustering(points, num_points, &mainCluster, 0);
    
    return 0;
}