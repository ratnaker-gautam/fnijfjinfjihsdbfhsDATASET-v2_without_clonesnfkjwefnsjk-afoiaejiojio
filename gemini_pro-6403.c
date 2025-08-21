//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

typedef struct {
    double x;
    double y;
} point;

typedef struct {
    point centroid;
    int size;
    point *points;
} cluster;

double distance(point p1, point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

cluster *create_cluster(point centroid) {
    cluster *c = malloc(sizeof(cluster));
    c->centroid = centroid;
    c->size = 0;
    c->points = NULL;
    return c;
}

void add_point_to_cluster(cluster *c, point p) {
    c->size++;
    c->points = realloc(c->points, c->size * sizeof(point));
    c->points[c->size - 1] = p;
}

void update_centroid(cluster *c) {
    double x = 0, y = 0;
    for (int i = 0; i < c->size; i++) {
        x += c->points[i].x;
        y += c->points[i].y;
    }
    c->centroid.x = x / c->size;
    c->centroid.y = y / c->size;
}

int main() {
    // Create a set of points
    point points[] = {
        {1, 2},
        {3, 4},
        {5, 6},
        {7, 8},
        {9, 10}
    };
    int num_points = sizeof(points) / sizeof(points[0]);

    // Create two initial clusters
    cluster *c1 = create_cluster((point){2, 3});
    cluster *c2 = create_cluster((point){6, 7});

    // Assign points to the closest cluster
    for (int i = 0; i < num_points; i++) {
        double d1 = distance(points[i], c1->centroid);
        double d2 = distance(points[i], c2->centroid);
        if (d1 < d2) {
            add_point_to_cluster(c1, points[i]);
        } else {
            add_point_to_cluster(c2, points[i]);
        }
    }

    // Update the centroids of the clusters
    update_centroid(c1);
    update_centroid(c2);

    // Print the clusters
    printf("Cluster 1:\n");
    for (int i = 0; i < c1->size; i++) {
        printf("(%f, %f)\n", c1->points[i].x, c1->points[i].y);
    }
    printf("Cluster 2:\n");
    for (int i = 0; i < c2->size; i++) {
        printf("(%f, %f)\n", c2->points[i].x, c2->points[i].y);
    }

    return 0;
}