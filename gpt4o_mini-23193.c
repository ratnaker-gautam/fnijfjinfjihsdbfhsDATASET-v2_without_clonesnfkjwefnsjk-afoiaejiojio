//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <time.h>

#define NUM_CLUSTERS 3
#define MAX_POINTS 100
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define THRESHOLD 0.001

typedef struct {
    double point[DIMENSIONS];
} Point;

typedef struct {
    Point centroid;
    Point points[MAX_POINTS];
    int point_count;
} Cluster;

typedef struct {
    Point *data;
    int data_size;
    Cluster *clusters;
    int cluster_count;
    int num_iterations;
} ThreadData;

double euclidean_distance(Point *p1, Point *p2) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (p1->point[i] - p2->point[i]) * (p1->point[i] - p2->point[i]);
    }
    return sqrt(sum);
}

void *assign_points_to_clusters(void *arg) {
    ThreadData *data = (ThreadData *)arg;

    for (int i = 0; i < data->data_size; i++) {
        double min_distance = INFINITY;
        int cluster_index = -1;

        for (int j = 0; j < data->cluster_count; j++) {
            double distance = euclidean_distance(&data->data[i], &data->clusters[j].centroid);
            
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        
        data->clusters[cluster_index].points[data->clusters[cluster_index].point_count] = data->data[i];
        data->clusters[cluster_index].point_count++;
    }
    
    return NULL;
}

void update_centroids(Cluster *clusters, int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        if (clusters[i].point_count == 0) continue;

        for (int j = 0; j < DIMENSIONS; j++) {
            double sum = 0.0;

            for (int k = 0; k < clusters[i].point_count; k++) {
                sum += clusters[i].points[k].point[j];
            }
            clusters[i].centroid.point[j] = sum / clusters[i].point_count;
        }
    }
}

void initialize_clusters(Cluster *clusters, int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        clusters[i].point_count = 0;
        clusters[i].centroid.point[0] = rand() % 100;
        clusters[i].centroid.point[1] = rand() % 100;
    }
}

void print_clusters(Cluster *clusters, int cluster_count) {
    for (int i = 0; i < cluster_count; i++) {
        printf("Cluster %d -> Centroid: (%.2f, %.2f)\n", i, clusters[i].centroid.point[0], clusters[i].centroid.point[1]);
        printf("Points:\n");
        for (int j = 0; j < clusters[i].point_count; j++) {
            printf("\t(%.2f, %.2f)\n", clusters[i].points[j].point[0], clusters[i].points[j].point[1]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));
    int num_points = 30;  // Total number of points
    Point data[MAX_POINTS];
    
    // Generate random points
    for (int i = 0; i < num_points; i++) {
        data[i].point[0] = rand() % 100;
        data[i].point[1] = rand() % 100;
    }
    
    Cluster clusters[NUM_CLUSTERS];
    initialize_clusters(clusters, NUM_CLUSTERS);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Reset point counts for each cluster
        for (int i = 0; i < NUM_CLUSTERS; i++) {
            clusters[i].point_count = 0;
        }

        ThreadData thread_data = {data, num_points, clusters, NUM_CLUSTERS, iter};

        pthread_t thread;
        pthread_create(&thread, NULL, assign_points_to_clusters, (void *)&thread_data);
        pthread_join(thread, NULL);

        update_centroids(clusters, NUM_CLUSTERS);
        printf("Iteration %d completed.\n", iter);
        print_clusters(clusters, NUM_CLUSTERS);
    }
    
    return 0;
}