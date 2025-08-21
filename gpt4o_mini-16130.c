//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define MAX_POINTS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2

typedef struct {
    double points[MAX_POINTS][DIMENSIONS];
    int num_points;
    int num_clusters;
    double centroids[MAX_CLUSTERS][DIMENSIONS];
    int cluster_assignments[MAX_POINTS];
} KMeansData;

typedef struct {
    int cluster_id;
    KMeansData *data;
} ThreadData;

void initialize_random_points(KMeansData *data) {
    for (int i = 0; i < data->num_points; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            data->points[i][j] = rand() % 100; // Random points within range [0, 100)
        }
    }
}

double calculate_distance(double a[], double b[]) {
    double distance = 0.0;
    for (int i = 0; i < DIMENSIONS; i++) {
        distance += pow(a[i] - b[i], 2);
    }
    return sqrt(distance);
}

void *assign_points_to_cluster(void *arg) {
    ThreadData *thread_data = (ThreadData *)arg;
    KMeansData *data = thread_data->data;
    int cluster_id = thread_data->cluster_id;

    for (int i = 0; i < data->num_points; i++) {
        double distance = calculate_distance(data->points[i], data->centroids[cluster_id]);
        if (data->cluster_assignments[i] == -1 || distance < calculate_distance(data->points[i], data->centroids[data->cluster_assignments[i]])) {
            data->cluster_assignments[i] = cluster_id;
        }
    }
    return NULL;
}

void calculate_centroids(KMeansData *data) {
    int cluster_counts[MAX_CLUSTERS] = {0};

    for (int i = 0; i < data->num_clusters; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            data->centroids[i][j] = 0.0;
        }
    }

    for (int i = 0; i < data->num_points; i++) {
        int cluster_id = data->cluster_assignments[i];
        if (cluster_id != -1) {
            cluster_counts[cluster_id]++;
            for (int j = 0; j < DIMENSIONS; j++) {
                data->centroids[cluster_id][j] += data->points[i][j];
            }
        }
    }

    for (int i = 0; i < data->num_clusters; i++) {
        if (cluster_counts[i] > 0) {
            for (int j = 0; j < DIMENSIONS; j++) {
                data->centroids[i][j] /= cluster_counts[i];
            }
        }
    }
}

int main() {
    srand(time(NULL));

    KMeansData data;
    data.num_points = 100;
    data.num_clusters = 3;

    initialize_random_points(&data);
    
    for (int i = 0; i < data.num_points; i++) {
        data.cluster_assignments[i] = -1; // Unassigned
    }

    // Initialize centroids
    for (int i = 0; i < data.num_clusters; i++) {
        for (int j = 0; j < DIMENSIONS; j++) {
            data.centroids[i][j] = data.points[i][j];
        }
    }

    for (int iteration = 0; iteration < 5; iteration++) {
        pthread_t threads[MAX_CLUSTERS];
        ThreadData thread_data[MAX_CLUSTERS];

        for (int i = 0; i < data.num_clusters; i++) {
            thread_data[i].cluster_id = i;
            thread_data[i].data = &data;
            pthread_create(&threads[i], NULL, assign_points_to_cluster, (void *)&thread_data[i]);
        }

        for (int i = 0; i < data.num_clusters; i++) {
            pthread_join(threads[i], NULL);
        }

        calculate_centroids(&data);
    }

    printf("Cluster Assignments:\n");
    for (int i = 0; i < data.num_points; i++) {
        printf("Point %d -> Cluster %d\n", i, data.cluster_assignments[i]);
    }

    printf("Centroids:\n");
    for (int i = 0; i < data.num_clusters; i++) {
        printf("Centroid %d: (", i);
        for (int j = 0; j < DIMENSIONS; j++) {
            printf("%f", data.centroids[i][j]);
            if (j < DIMENSIONS - 1) printf(", ");
        }
        printf(")\n");
    }

    return 0;
}