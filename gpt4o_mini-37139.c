//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>
#include <math.h>
#include <time.h>

#define MAX_DATA_POINTS 100
#define MAX_DIMENSIONS 2
#define MAX_CLUSTERS 5
#define MAX_ITERATIONS 100

typedef struct {
    double data[MAX_DATA_POINTS][MAX_DIMENSIONS];
    int data_size;
    int num_clusters;
    double centroids[MAX_CLUSTERS][MAX_DIMENSIONS];
    int cluster_assignments[MAX_DATA_POINTS];
} kmeans_t;

typedef struct {
    kmeans_t* kmeans;
    int thread_id;
    int num_threads;
} thread_arg_t;

void initialize_centroids(kmeans_t* kmeans) {
    for (int i = 0; i < kmeans->num_clusters; i++) {
        for (int d = 0; d < MAX_DIMENSIONS; d++) {
            kmeans->centroids[i][d] = kmeans->data[i][d];  // Use first k points as initial centroids
        }
    }
}

double euclidean_distance(double* point1, double* point2) {
    double distance = 0.0;
    for (int d = 0; d < MAX_DIMENSIONS; d++) {
        distance += (point1[d] - point2[d]) * (point1[d] - point2[d]);
    }
    return sqrt(distance);
}

void* assign_clusters(void* arg) {
    thread_arg_t* thread_data = (thread_arg_t*)arg;
    kmeans_t* kmeans = thread_data->kmeans;
    int num_threads = thread_data->num_threads;
    
    for (int i = thread_data->thread_id; i < kmeans->data_size; i += num_threads) {
        int closest_cluster = 0;
        double min_distance = euclidean_distance(kmeans->data[i], kmeans->centroids[0]);

        for (int j = 1; j < kmeans->num_clusters; j++) {
            double distance = euclidean_distance(kmeans->data[i], kmeans->centroids[j]);
            if (distance < min_distance) {
                min_distance = distance;
                closest_cluster = j;
            }
        }
        kmeans->cluster_assignments[i] = closest_cluster;
    }
    return NULL;
}

void* update_centroids(void* arg) {
    kmeans_t* kmeans = (kmeans_t*)arg;
    int count[MAX_CLUSTERS] = {0};
    double sum[MAX_CLUSTERS][MAX_DIMENSIONS] = {0.0};

    for (int i = 0; i < kmeans->data_size; i++) {
        int cluster = kmeans->cluster_assignments[i];
        count[cluster]++;
        for(int d = 0; d < MAX_DIMENSIONS; d++) {
            sum[cluster][d] += kmeans->data[i][d];
        }
    }

    for (int j = 0; j < kmeans->num_clusters; j++) {
        if (count[j] > 0) {
            for (int d = 0; d < MAX_DIMENSIONS; d++) {
                kmeans->centroids[j][d] = sum[j][d] / count[j];
            }
        }
    }
    return NULL;
}

void kmeans_clustering(kmeans_t* kmeans) {
    pthread_t threads[MAX_CLUSTERS];
    thread_arg_t thread_args[MAX_CLUSTERS];

    initialize_centroids(kmeans);

    for (int iter = 0; iter < MAX_ITERATIONS; iter++) {
        for (int t = 0; t < kmeans->num_clusters; t++) {
            thread_args[t].kmeans = kmeans;
            thread_args[t].thread_id = t;
            thread_args[t].num_threads = kmeans->num_clusters;
            pthread_create(&threads[t], NULL, assign_clusters, (void*)&thread_args[t]);
        }
        
        for (int t = 0; t < kmeans->num_clusters; t++) {
            pthread_join(threads[t], NULL);
        }

        update_centroids(kmeans);
    }
}

void print_results(kmeans_t* kmeans) {
    printf("Cluster Assignments:\n");
    for (int i = 0; i < kmeans->data_size; i++) {
        printf("Data Point (%lf, %lf) assigned to Cluster %d\n",
               kmeans->data[i][0], kmeans->data[i][1], kmeans->cluster_assignments[i]);
    }
}

int main() {
    kmeans_t kmeans;
    kmeans.data_size = 10;  // Example size
    kmeans.num_clusters = 3; // Example amount

    // Example data
    double example_data[10][2] = {
        {1.0, 2.0}, {1.5, 1.8}, {5.0, 8.0},
        {8.0, 8.0}, {1.0, 0.6}, {9.0, 11.0},
        {8.0, 2.0}, {10.0, 2.0}, {9.0, 3.0}, {7.0, 6.0}
    };
    
    for (int i = 0; i < kmeans.data_size; i++) {
        kmeans.data[i][0] = example_data[i][0];
        kmeans.data[i][1] = example_data[i][1];
    }

    kmeans_clustering(&kmeans);
    print_results(&kmeans);

    return 0;
}