//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_NODES 100
#define MAX_ITERATIONS 100
#define EPSILON 0.001

typedef struct {
    double x;
    double y;
    int cluster;
} Node;

typedef struct {
    double x;
    double y;
} Centroid;

void initialize_nodes(Node nodes[], int count) {
    for (int i = 0; i < count; i++) {
        nodes[i].x = (double)(rand() % 100) / 100.0 * 100.0; // Random x between 0 and 100
        nodes[i].y = (double)(rand() % 100) / 100.0 * 100.0; // Random y between 0 and 100
        nodes[i].cluster = -1; // Not assigned yet
    }
}

void initialize_centroids(Centroid centroids[], Node nodes[], int k) {
    for (int i = 0; i < k; i++) {
        centroids[i].x = nodes[i].x;
        centroids[i].y = nodes[i].y;
    }
}

double euclidean_distance(Node node, Centroid centroid) {
    return sqrt(pow(node.x - centroid.x, 2) + pow(node.y - centroid.y, 2));
}

void assign_clusters(Node nodes[], Centroid centroids[], int k, int count) {
    for (int i = 0; i < count; i++) {
        double min_distance = INFINITY;
        for (int j = 0; j < k; j++) {
            double distance = euclidean_distance(nodes[i], centroids[j]);
            if (distance < min_distance) {
                min_distance = distance;
                nodes[i].cluster = j;
            }
        }
    }
}

void update_centroids(Centroid centroids[], Node nodes[], int k, int count) {
    int cluster_size[MAX_NODES] = {0};
    for (int j = 0; j < k; j++) {
        centroids[j].x = 0.0;
        centroids[j].y = 0.0;
    }
    
    for (int i = 0; i < count; i++) {
        centroids[nodes[i].cluster].x += nodes[i].x;
        centroids[nodes[i].cluster].y += nodes[i].y;
        cluster_size[nodes[i].cluster]++;
    }

    for (int j = 0; j < k; j++) {
        if (cluster_size[j] > 0) {
            centroids[j].x /= cluster_size[j];
            centroids[j].y /= cluster_size[j];
        }
    }
}

int main() {
    srand(time(NULL));
    int num_nodes = 50; // Total number of nodes (data points)
    int k = 5; // Number of desired clusters
    Node nodes[MAX_NODES];
    Centroid centroids[MAX_NODES];
    
    initialize_nodes(nodes, num_nodes);
    initialize_centroids(centroids, nodes, k);
    
    printf("=== Cyberpunk Clustering Initiated ===\n");
    
    for (int iteration = 0; iteration < MAX_ITERATIONS; iteration++) {
        int cluster_changed = 0;

        assign_clusters(nodes, centroids, k, num_nodes);
        
        Centroid old_centroids[MAX_NODES];
        for (int j = 0; j < k; j++) {
            old_centroids[j] = centroids[j];
        }

        update_centroids(centroids, nodes, k, num_nodes);

        for (int j = 0; j < k; j++) {
            if (fabs(centroids[j].x - old_centroids[j].x) > EPSILON ||
                fabs(centroids[j].y - old_centroids[j].y) > EPSILON) {
                cluster_changed = 1;
            }
        }

        if (!cluster_changed) {
            break; // Convergence achieved
        }
    }

    printf("Final Clusters:\n");
    for (int i = 0; i < num_nodes; i++) {
        printf("Node (%.2f, %.2f) belongs to cluster %d\n", nodes[i].x, nodes[i].y, nodes[i].cluster);
    }
    
    printf("=== End of the Cyberpunk Clustering ===\n");
    return 0;
}