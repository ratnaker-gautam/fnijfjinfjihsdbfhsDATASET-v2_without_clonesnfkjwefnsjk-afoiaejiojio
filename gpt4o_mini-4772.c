//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define MAX_CHAOS 100
#define MAX_POINTS 50
#define TENTACLES 10
#define DRIFT 5.0
#define DIMENSIONS 2

typedef struct {
    float coordinates[DIMENSIONS];
} Point;

typedef struct {
    Point center;
    int size;
    Point points[MAX_POINTS];
} Cluster;

Point generate_random_point() {
    Point p;
    for (int i = 0; i < DIMENSIONS; i++) {
        p.coordinates[i] = rand() % MAX_CHAOS;
    }
    return p;
}

float euclidean_distance(Point a, Point b) {
    float sum = 0.0f;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (a.coordinates[i] - b.coordinates[i]) * (a.coordinates[i] - b.coordinates[i]);
    }
    return sqrt(sum);
}

void initialize_clusters(Cluster clusters[TENTACLES]) {
    for (int i = 0; i < TENTACLES; i++) {
        clusters[i].center = generate_random_point();
        clusters[i].size = 0;
    }
}

void add_point_to_cluster(Cluster *cluster, Point p) {
    if (cluster->size < MAX_POINTS) {
        cluster->points[cluster->size++] = p;
    }
}

void clear_clusters(Cluster clusters[TENTACLES]) {
    for (int i = 0; i < TENTACLES; i++) {
        clusters[i].size = 0;
    }
}

void update_cluster_centers(Cluster clusters[TENTACLES]) {
    for (int i = 0; i < TENTACLES; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            float sum = 0.0f;
            for (int k = 0; k < clusters[i].size; k++) {
                sum += clusters[i].points[k].coordinates[j];
            }
            clusters[i].center.coordinates[j] = clusters[i].size > 0 ? sum / clusters[i].size : 0;
        }
    }
}

int find_closest_cluster(Point p, Cluster clusters[TENTACLES]) {
    int closest = 0;
    float min_distance = euclidean_distance(p, clusters[0].center);
    for (int i = 1; i < TENTACLES; i++) {
        float distance = euclidean_distance(p, clusters[i].center);
        if (distance < min_distance) {
            min_distance = distance;
            closest = i;
        }
    }
    return closest;
}

void print_clusters(Cluster clusters[TENTACLES]) {
    for (int i = 0; i < TENTACLES; i++) {
        printf("Cluster %d:\n", i);
        printf(" Center: (%.2f, %.2f)\n", clusters[i].center.coordinates[0], clusters[i].center.coordinates[1]);
        printf(" Points:\n");
        for (int j = 0; j < clusters[i].size; j++) {
            printf("  (%.2f, %.2f)\n", clusters[i].points[j].coordinates[0], clusters[i].points[j].coordinates[1]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    Cluster clusters[TENTACLES];
    Point everyone[MAX_POINTS];

    // Like the clouds chase the moon, we generate our points 
    for (int i = 0; i < MAX_POINTS; i++) {
        everyone[i] = generate_random_point();
    }

    // Now we prepare the surrealist space of clusters
    initialize_clusters(clusters);
    for (int iteration = 0; iteration < DRIFT; iteration++) {
        clear_clusters(clusters);
        
        // Spiraling, as a leaf drifting on the wind, assign points to clusters
        for (int i = 0; i < MAX_POINTS; i++) {
            int closest = find_closest_cluster(everyone[i], clusters);
            add_point_to_cluster(&clusters[closest], everyone[i]);
        }

        // Update the cluster centers like a clock ticking 
        update_cluster_centers(clusters);
        
        // Hear the soft whispers of the clusters unveiling themselves
        print_clusters(clusters);
    }

    return 0;
}