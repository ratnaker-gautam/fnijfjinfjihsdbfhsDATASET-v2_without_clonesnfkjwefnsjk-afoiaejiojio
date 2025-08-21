//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSION 2
#define NUM_THREADS 4

typedef struct {
    double point[DIMENSION];
} DataPoint;

typedef struct {
    DataPoint points[MAX_POINTS];
    int point_count;
    double centroid[DIMENSION];
    int id;
} Cluster;

typedef struct {
    int thread_id;
    Cluster *clusters;
    DataPoint *data_points;
    int num_points;
    int num_clusters;
    int *assignments;
} ThreadArgs;

Cluster clusters[MAX_CLUSTERS];
DataPoint data_points[MAX_POINTS];
int assignments[MAX_POINTS];
int num_points = 0;
int num_clusters = 3;

double distance(double *a, double *b) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSION; i++) {
        sum += (a[i] - b[i]) * (a[i] - b[i]);
    }
    return sqrt(sum);
}

void *assign_to_clusters(void *args) {
    ThreadArgs *threadArgs = (ThreadArgs *)args;
    int thread_id = threadArgs->thread_id;
    Cluster *clusters = threadArgs->clusters;
    DataPoint *data_points = threadArgs->data_points;
    int *assignments = threadArgs->assignments;

    for (int i = thread_id; i < threadArgs->num_points; i += NUM_THREADS) {
        double min_dist = INFINITY;
        int closest_cluster = -1;

        for (int j = 0; j < threadArgs->num_clusters; j++) {
            double dist = distance(data_points[i].point, clusters[j].centroid);
            if (dist < min_dist) {
                min_dist = dist;
                closest_cluster = j;
            }
        }
        assignments[i] = closest_cluster;
    }
    pthread_exit(NULL);
}

void update_centroids() {
    for (int j = 0; j < num_clusters; j++) {
        for (int d = 0; d < DIMENSION; d++) {
            clusters[j].centroid[d] = 0.0;
        }
        clusters[j].point_count = 0;
    }

    for (int i = 0; i < num_points; i++) {
        int cluster_id = assignments[i];
        clusters[cluster_id].points[clusters[cluster_id].point_count++] = data_points[i];
        for (int d = 0; d < DIMENSION; d++) {
            clusters[cluster_id].centroid[d] += data_points[i].point[d];
        }
    }

    for (int j = 0; j < num_clusters; j++) {
        for (int d = 0; d < DIMENSION; d++) {
            if (clusters[j].point_count > 0) {
                clusters[j].centroid[d] /= clusters[j].point_count;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    // Generate random data points
    for (int i = 0; i < MAX_POINTS; i++) {
        for (int d = 0; d < DIMENSION; d++) {
            data_points[i].point[d] = (double)(rand() % 100) + (rand() / (RAND_MAX + 1.0));
        }
        assignments[i] = -1;
    }
    num_points = MAX_POINTS;

    // Initialize clusters with random centroids
    for (int j = 0; j < num_clusters; j++) {
        clusters[j].id = j;
        for (int d = 0; d < DIMENSION; d++) {
            clusters[j].centroid[d] = data_points[rand() % num_points].point[d];
        }
    }

    // Main loop of K-Means
    for (int iteration = 0; iteration < 10; iteration++) {
        pthread_t threads[NUM_THREADS];
        ThreadArgs args[NUM_THREADS];

        // Assign data points to the nearest cluster
        for (int thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
            args[thread_id].thread_id = thread_id;
            args[thread_id].clusters = clusters;
            args[thread_id].data_points = data_points;
            args[thread_id].num_points = num_points;
            args[thread_id].num_clusters = num_clusters;
            args[thread_id].assignments = assignments;
            pthread_create(&threads[thread_id], NULL, assign_to_clusters, (void *)&args[thread_id]);
        }

        for (int thread_id = 0; thread_id < NUM_THREADS; thread_id++) {
            pthread_join(threads[thread_id], NULL);
        }

        update_centroids();

        // Print current cluster centroids
        printf("Iteration %d:\n", iteration);
        for (int j = 0; j < num_clusters; j++) {
            printf("Cluster %d Centroid: (", j);
            for (int d = 0; d < DIMENSION; d++) {
                printf("%f", clusters[j].centroid[d]);
                if (d < DIMENSION - 1) printf(", ");
            }
            printf(")\n");
        }
        printf("\n");
    }

    return 0;
}