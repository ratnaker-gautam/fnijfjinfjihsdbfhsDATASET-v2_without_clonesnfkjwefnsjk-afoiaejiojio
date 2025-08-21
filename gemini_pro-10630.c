//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 10

typedef struct {
    double x;
    double y;
} point_t;

typedef struct {
    point_t *points;
    int num_points;
} cluster_t;

double distance(point_t *point1, point_t *point2) {
    return sqrt(pow(point1->x - point2->x, 2) + pow(point1->y - point2->y, 2));
}

cluster_t *create_cluster(point_t *points, int num_points) {
    cluster_t *cluster = malloc(sizeof(cluster_t));
    if (cluster == NULL) {
        return NULL;
    }

    cluster->points = malloc(sizeof(point_t) * num_points);
    if (cluster->points == NULL) {
        free(cluster);
        return NULL;
    }

    cluster->num_points = num_points;
    for (int i = 0; i < num_points; i++) {
        cluster->points[i] = points[i];
    }

    return cluster;
}

void free_cluster(cluster_t *cluster) {
    free(cluster->points);
    free(cluster);
}

int main() {
    // Generate some random points
    point_t points[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Create a list of clusters
    cluster_t *clusters[MAX_CLUSTERS];
    int num_clusters = 0;

    // Initialize the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i] = create_cluster(NULL, 0);
    }

    // Assign each point to the nearest cluster
    for (int i = 0; i < MAX_POINTS; i++) {
        double min_distance = INFINITY;
        int nearest_cluster = -1;
        for (int j = 0; j < MAX_CLUSTERS; j++) {
            double distance_to_cluster = distance(&points[i], &clusters[j]->points[0]);
            if (distance_to_cluster < min_distance) {
                min_distance = distance_to_cluster;
                nearest_cluster = j;
            }
        }
        clusters[nearest_cluster]->points = realloc(clusters[nearest_cluster]->points, sizeof(point_t) * (clusters[nearest_cluster]->num_points + 1));
        clusters[nearest_cluster]->points[clusters[nearest_cluster]->num_points] = points[i];
        clusters[nearest_cluster]->num_points++;
    }

    // Print the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d: ", i);
        for (int j = 0; j < clusters[i]->num_points; j++) {
            printf("(%f, %f) ", clusters[i]->points[j].x, clusters[i]->points[j].y);
        }
        printf("\n");
    }

    // Free the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        free_cluster(clusters[i]);
    }

    return 0;
}