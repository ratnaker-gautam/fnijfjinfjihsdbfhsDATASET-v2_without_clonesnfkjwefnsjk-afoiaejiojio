//Falcon-180B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_CLUSTERS 10
#define MAX_POINTS 100

typedef struct point {
    int x;
    int y;
} Point;

typedef struct cluster {
    int num_points;
    Point *points;
} Cluster;

void generate_random_points(Point *points, int num_points) {
    srand(time(NULL));
    for (int i = 0; i < num_points; i++) {
        points[i].x = rand() % 100;
        points[i].y = rand() % 100;
    }
}

double euclidean_distance(Point p1, Point p2) {
    return sqrt(pow(p1.x - p2.x, 2) + pow(p1.y - p2.y, 2));
}

void k_means_clustering(Point *points, int num_points, int num_clusters, Cluster *clusters) {
    int *cluster_assignments = malloc(num_points * sizeof(int));
    for (int i = 0; i < num_points; i++) {
        cluster_assignments[i] = rand() % num_clusters;
    }

    for (int iteration = 0; iteration < 100; iteration++) {
        for (int i = 0; i < num_points; i++) {
            int cluster_index = cluster_assignments[i];
            clusters[cluster_index].num_points++;
            clusters[cluster_index].points = realloc(clusters[cluster_index].points, sizeof(Point) * clusters[cluster_index].num_points);
            clusters[cluster_index].points[clusters[cluster_index].num_points - 1] = points[i];
        }

        int *new_cluster_assignments = malloc(num_points * sizeof(int));
        for (int i = 0; i < num_points; i++) {
            double min_distance = 1e6;
            int min_index = -1;
            for (int j = 0; j < num_clusters; j++) {
                double distance = 0;
                for (int k = 0; k < clusters[j].num_points; k++) {
                    distance += euclidean_distance(points[i], clusters[j].points[k]);
                }
                distance /= clusters[j].num_points;
                if (distance < min_distance) {
                    min_distance = distance;
                    min_index = j;
                }
            }
            new_cluster_assignments[i] = min_index;
        }

        free(cluster_assignments);
        cluster_assignments = new_cluster_assignments;
    }

    free(cluster_assignments);
}

void print_clusters(Cluster *clusters, int num_clusters) {
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].num_points; j++) {
            printf("(%d, %d)\n", clusters[i].points[j].x, clusters[i].points[j].y);
        }
    }
}

int main() {
    Point points[MAX_POINTS];
    generate_random_points(points, 50);

    Cluster clusters[MAX_CLUSTERS];
    k_means_clustering(points, 50, 3, clusters);

    print_clusters(clusters, 3);

    return 0;
}