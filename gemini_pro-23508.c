//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10

typedef struct {
    double x, y;
} point;

typedef struct {
    point centroid;
    int num_points;
    point* points;
} cluster;

cluster* create_cluster(point centroid) {
    cluster* c = malloc(sizeof(cluster));
    c->centroid = centroid;
    c->num_points = 0;
    c->points = NULL;
    return c;
}

void destroy_cluster(cluster* c) {
    free(c->points);
    free(c);
}

void add_point_to_cluster(cluster* c, point p) {
    c->points = realloc(c->points, (c->num_points + 1) * sizeof(point));
    c->points[c->num_points++] = p;
}

double distance(point p1, point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

point calculate_centroid(cluster* c) {
    point centroid = {0, 0};
    for (int i = 0; i < c->num_points; i++) {
        centroid.x += c->points[i].x;
        centroid.y += c->points[i].y;
    }
    centroid.x /= c->num_points;
    centroid.y /= c->num_points;
    return centroid;
}

int main() {
    // Generate some random points
    point points[MAX_POINTS];
    for (int i = 0; i < MAX_POINTS; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    // Initialize the clusters
    cluster* clusters[MAX_CLUSTERS];
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        clusters[i] = create_cluster((point){rand() % 100, rand() % 100});
    }

    // Iterate over the points and assign them to the closest cluster
    for (int i = 0; i < MAX_POINTS; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < MAX_CLUSTERS; j++) {
            double distance_to_cluster = distance(points[i], clusters[j]->centroid);
            if (distance_to_cluster < min_distance) {
                min_distance = distance_to_cluster;
                closest_cluster = j;
            }
        }
        add_point_to_cluster(clusters[closest_cluster], points[i]);
    }

    // Print the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i]->num_points; j++) {
            printf("  (%f, %f)\n", clusters[i]->points[j].x, clusters[i]->points[j].y);
        }
        printf("\n");
    }

    // Free the clusters
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        destroy_cluster(clusters[i]);
    }

    return 0;
}