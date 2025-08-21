//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: asynchronous
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_CLUSTERS 3
#define NUM_POINTS 100
#define NUM_THREADS 4

typedef struct {
  int num_points;
  float *points;
  int *cluster_assignments;
  pthread_mutex_t mutex;
} cluster_t;

typedef struct {
  cluster_t *clusters;
  int num_clusters;
  pthread_barrier_t barrier;
} clustering_data_t;

void *cluster_points(void *data) {
  clustering_data_t *clustering_data = (clustering_data_t *)data;

  for (int i = 0; i < clustering_data->num_clusters; i++) {
    cluster_t *cluster = &clustering_data->clusters[i];

    for (int j = 0; j < cluster->num_points; j++) {
      // Calculate the distance between the point and the cluster centroid.
      float distance = 0.0;
      for (int k = 0; k < cluster->num_points; k++) {
        distance += (cluster->points[k] - cluster->points[j]) * (cluster->points[k] - cluster->points[j]);
      }
      distance = sqrt(distance);

      // Assign the point to the cluster with the smallest distance.
      pthread_mutex_lock(&cluster->mutex);
      if (distance < cluster->cluster_assignments[j]) {
        cluster->cluster_assignments[j] = i;
      }
      pthread_mutex_unlock(&cluster->mutex);
    }
  }

  pthread_barrier_wait(&clustering_data->barrier);

  return NULL;
}

int main() {
  // Create the clusters.
  cluster_t clusters[NUM_CLUSTERS];
  for (int i = 0; i < NUM_CLUSTERS; i++) {
    clusters[i].num_points = NUM_POINTS;
    clusters[i].points = malloc(NUM_POINTS * sizeof(float));
    clusters[i].cluster_assignments = malloc(NUM_POINTS * sizeof(int));
    pthread_mutex_init(&clusters[i].mutex, NULL);
  }

  // Create the clustering data.
  clustering_data_t clustering_data;
  clustering_data.clusters = clusters;
  clustering_data.num_clusters = NUM_CLUSTERS;
  pthread_barrier_init(&clustering_data.barrier, NULL, NUM_THREADS);

  // Create the threads.
  pthread_t threads[NUM_THREADS];
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_create(&threads[i], NULL, cluster_points, &clustering_data);
  }

  // Join the threads.
  for (int i = 0; i < NUM_THREADS; i++) {
    pthread_join(threads[i], NULL);
  }

  // Print the cluster assignments.
  for (int i = 0; i < NUM_CLUSTERS; i++) {
    cluster_t *cluster = &clusters[i];

    printf("Cluster %d:\n", i);
    for (int j = 0; j < cluster->num_points; j++) {
      printf("  Point %d: %f\n", j, cluster->points[j]);
    }
  }

  // Free the memory.
  for (int i = 0; i < NUM_CLUSTERS; i++) {
    cluster_t *cluster = &clusters[i];

    free(cluster->points);
    free(cluster->cluster_assignments);
    pthread_mutex_destroy(&cluster->mutex);
  }

  pthread_barrier_destroy(&clustering_data.barrier);

  return 0;
}