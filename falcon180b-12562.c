//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100

typedef struct {
    int id;
    double x, y;
} Point;

typedef struct {
    int num_points;
    Point *points;
} Cluster;

void initialize_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].num_points = 0;
        clusters[i].points = NULL;
    }
}

void add_point_to_cluster(Cluster *cluster, Point point) {
    cluster->points = realloc(cluster->points, sizeof(Point) * (cluster->num_points + 1));
    cluster->points[cluster->num_points++] = point;
}

double euclidean_distance(Point p1, Point p2) {
    double dx = p1.x - p2.x;
    double dy = p1.y - p2.y;
    return sqrt(dx * dx + dy * dy);
}

void kmeans_clustering(Point *points, int num_points, int num_clusters, Cluster *clusters) {
    initialize_clusters(clusters, num_clusters);

    for (int i = 0; i < num_points; i++) {
        int min_distance_index = 0;
        double min_distance = euclidean_distance(points[i], clusters[0].points[0]);

        for (int j = 1; j < num_clusters; j++) {
            double distance = euclidean_distance(points[i], clusters[j].points[0]);

            if (distance < min_distance) {
                min_distance = distance;
                min_distance_index = j;
            }
        }

        add_point_to_cluster(&clusters[min_distance_index], points[i]);
    }
}

void print_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);

        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%d, %lf)\n", clusters[i].points[j].id, clusters[i].points[j].x);
        }
    }
}

int main() {
    Point points[MAX_POINTS];
    Cluster clusters[MAX_CLUSTERS];

    int num_points = 0;
    int num_clusters = 3;

    srand(time(NULL));

    for (int i = 0; i < num_points; i++) {
        points[i].id = i;
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }

    kmeans_clustering(points, num_points, num_clusters, clusters);

    print_clusters(clusters, num_clusters);

    return 0;
}