//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_DATA_POINTS 100
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define INF 1e9

typedef struct {
    float point[DIMENSIONS];
} DataPoint;

typedef struct {
    DataPoint center;
    int count;
    DataPoint points[MAX_DATA_POINTS];
} Cluster;

float euclidean_distance(DataPoint a, DataPoint b) {
    return sqrt(pow(a.point[0] - b.point[0], 2) + pow(a.point[1] - b.point[1], 2));
}

void initialize_clusters(Cluster clusters[], int k, DataPoint data[], int data_size) {
    for (int i = 0; i < k; i++) {
        clusters[i].center = data[rand() % data_size];
        clusters[i].count = 0;
    }
}

void assign_points_to_clusters(DataPoint data[], int data_size, Cluster clusters[], int k) {
    for (int i = 0; i < data_size; i++) {
        float min_distance = INF;
        int cluster_index = 0;
        
        for (int j = 0; j < k; j++) {
            float distance = euclidean_distance(data[i], clusters[j].center);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        clusters[cluster_index].points[clusters[cluster_index].count] = data[i];
        clusters[cluster_index].count++;
    }
}

void update_centers(Cluster clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (clusters[i].count == 0) continue; // Avoid division by zero
        
        clusters[i].center.point[0] = 0;
        clusters[i].center.point[1] = 0;
        
        for (int j = 0; j < clusters[i].count; j++) {
            clusters[i].center.point[0] += clusters[i].points[j].point[0];
            clusters[i].center.point[1] += clusters[i].points[j].point[1];
        }
        
        clusters[i].center.point[0] /= clusters[i].count;
        clusters[i].center.point[1] /= clusters[i].count;
    }
}

int main() {
    srand(time(NULL));
    int num_points = 30;
    int num_clusters = 3;
    DataPoint data[MAX_DATA_POINTS];
    
    // Generating surreal data points
    for (int i = 0; i < num_points; i++) {
        data[i].point[0] = (float)(rand() % 100) + (float)(rand() % 100) / 100;
        data[i].point[1] = (float)(rand() % 100) + (float)(rand() % 100) / 100;
    }
    
    // Clusters to wander through the dreams
    Cluster clusters[MAX_CLUSTERS];
    initialize_clusters(clusters, num_clusters, data, num_points);

    // The dance of allocation
    for (int iteration = 0; iteration < 100; iteration++) {
        assign_points_to_clusters(data, num_points, clusters, num_clusters);
        update_centers(clusters, num_clusters);
        
        // Print the surreal state of clusters
        printf("Iteration %d:\n", iteration + 1);
        for (int i = 0; i < num_clusters; i++) {
            printf("Cluster %d Center: (%.2f, %.2f) with %d points.\n",
                   i+1, clusters[i].center.point[0], clusters[i].center.point[1],
                   clusters[i].count);
        }
        printf("-----------\n");

        // Reinitialize point storage for the next iteration
        for (int i = 0; i < num_clusters; i++) {
            clusters[i].count = 0;
        }
    }

    // Final surreal vision of clusters
    printf("Final cluster centers:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Final Cluster %d Center: (%.2f, %.2f)\n",
               i + 1, clusters[i].center.point[0], clusters[i].center.point[1]);
    }

    return 0;
}