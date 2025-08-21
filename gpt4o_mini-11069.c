//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <pthread.h>
#include <string.h>

#define MAX_POINTS 1000
#define MAX_CLUSTERS 10
#define DIMENSIONS 2
#define MAX_ITERATIONS 100
#define EPSILON 0.0001

typedef struct {
    double points[MAX_POINTS][DIMENSIONS];
    int num_points;
} DataSet;

typedef struct {
    double center[DIMENSIONS];
    double sum[DIMENSIONS];
    int count;
} Cluster;

typedef struct {
    DataSet *data;
    Cluster clusters[MAX_CLUSTERS];
    int k;
    int id;
    int total_workers;
} ThreadData;

void initialize_clusters(Cluster clusters[], int k, DataSet *data) {
    for (int i = 0; i < k; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            clusters[i].center[j] = data->points[rand() % data->num_points][j];
            clusters[i].sum[j] = 0;
        }
        clusters[i].count = 0;
    }
}

double calculate_distance(double *point1, double *point2) {
    double sum = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        sum += (point1[i] - point2[i]) * (point1[i] - point2[i]);
    }
    return sqrt(sum);
}

void *kmeans_worker(void *arg) {
    ThreadData *thread_data = (ThreadData *)arg;
    DataSet *data = thread_data->data;
    Cluster clusters[MAX_CLUSTERS];
    int k = thread_data->k;
    
    initialize_clusters(clusters, k, data);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        // Resetting clusters
        for (int i = 0; i < k; i++) {
            clusters[i].count = 0;
            for (int j = 0; j < DIMENSIONS; j++) {
                clusters[i].sum[j] = 0.0;
            }
        }

        // Cluster assignment
        for (int i = thread_data->id; i < data->num_points; i += thread_data->total_workers) {
            double min_dist = INFINITY;
            int cluster_index = 0;
            for (int j = 0; j < k; j++) {
                double dist = calculate_distance(data->points[i], clusters[j].center);
                if (dist < min_dist) {
                    min_dist = dist;
                    cluster_index = j;
                }
            }
            for (int j = 0; j < DIMENSIONS; j++) {
                clusters[cluster_index].sum[j] += data->points[i][j];
            }
            clusters[cluster_index].count++;
        }

        // Update centers
        for (int i = 0; i < k; i++) {
            if (clusters[i].count > 0) {
                for (int j = 0; j < DIMENSIONS; j++) {
                    clusters[i].center[j] = clusters[i].sum[j] / clusters[i].count;
                }
            }
        }
    }

    memcpy(thread_data->clusters, clusters, sizeof(clusters));
    pthread_exit(0);
}

void merge_clusters(Cluster clusters[], Cluster local_clusters[], int k) {
    for (int i = 0; i < k; i++) {
        if (local_clusters[i].count > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                clusters[i].sum[j] += local_clusters[i].sum[j];
            }
            clusters[i].count += local_clusters[i].count;
        }
    }
}

int main() {
    srand(time(NULL));

    DataSet data;
    data.num_points = 100; // Simulating 100 points
    for (int i = 0; i < data.num_points; i++) {
        data.points[i][0] = (rand() % 100) / 10.0; // Random x
        data.points[i][1] = (rand() % 100) / 10.0; // Random y
    }

    int k = 3; // Number of desired clusters
    int num_workers = 4; // Simulating 4 workers
    pthread_t threads[num_workers];
    ThreadData thread_data[num_workers];
    Cluster final_clusters[MAX_CLUSTERS];

    for (int i = 0; i < num_workers; i++) {
        thread_data[i].data = &data;
        thread_data[i].k = k;
        thread_data[i].id = i;
        thread_data[i].total_workers = num_workers;
        pthread_create(&threads[i], NULL, kmeans_worker, (void *)&thread_data[i]);
    }

    for (int i = 0; i < num_workers; i++) {
        pthread_join(threads[i], NULL);
        merge_clusters(final_clusters, thread_data[i].clusters, k);
    }

    // Calculate final cluster centers
    for (int i = 0; i < k; i++) {
        if (final_clusters[i].count > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                final_clusters[i].center[j] = final_clusters[i].sum[j] / final_clusters[i].count;
            }
            printf("Cluster %d center: (%f, %f)\n", i, final_clusters[i].center[0], final_clusters[i].center[1]);
        }
    }

    return 0;
}