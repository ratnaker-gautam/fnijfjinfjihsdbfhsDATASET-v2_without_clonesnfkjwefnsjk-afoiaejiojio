//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: post-apocalyptic
// Amidst the desolate wasteland, where rusted remnants of once-thriving cities now litter the barren landscape, a lone survivor named RAVEN emerges from the shadows with a desperate mission.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Define the coordinates of each survivor's shelter as a point in 2D space
struct Shelter {
  double x;
  double y;
};

// Define the Survivor structure, which includes a pointer to the shelter and a unique ID
struct Survivor {
  struct Shelter* shelter;
  int id;
};

// Define the constants for the algorithm
#define MIN_DISTANCE 100 // The minimum distance between survivors to be considered in the same cluster
#define MAX_ITERATIONS 100 // The maximum number of iterations for the clustering algorithm

// Function to calculate the distance between two survivors
double calculate_distance(struct Survivor* s1, struct Survivor* s2) {
  double dx = s1->shelter->x - s2->shelter->x;
  double dy = s1->shelter->y - s2->shelter->y;
  return sqrt(dx * dx + dy * dy);
}

// Function to find the closest survivor to a given survivor
struct Survivor* find_closest_survivor(struct Survivor* survivor, struct Survivor* survivors, int num_survivors) {
  struct Survivor* closest_survivor = NULL;
  double closest_distance = INFINITY;

  for (int i = 0; i < num_survivors; i++) {
    if (survivor == &survivors[i]) {
      continue;
    }

    double distance = calculate_distance(survivor, &survivors[i]);
    if (distance < closest_distance) {
      closest_distance = distance;
      closest_survivor = &survivors[i];
    }
  }

  return closest_survivor;
}

// Function to perform the clustering algorithm
void cluster_survivors(struct Survivor* survivors, int num_survivors) {
  int num_clusters = 0;
  int cluster_ids[num_survivors];

  // Initialize cluster IDs to -1, indicating that no survivor has been assigned to a cluster yet
  for (int i = 0; i < num_survivors; i++) {
    cluster_ids[i] = -1;
  }

  // Iterate through the survivors and assign them to clusters
  for (int i = 0; i < num_survivors; i++) {
    if (cluster_ids[i] == -1) { // If the survivor has not been assigned to a cluster yet
      num_clusters++; // Create a new cluster
      cluster_ids[i] = num_clusters; // Assign the survivor to the new cluster

      // Find the survivors that are closest to the current survivor and assign them to the same cluster
      struct Survivor* closest_survivor = find_closest_survivor(&survivors[i], survivors, num_survivors);
      while (closest_survivor != NULL) {
        cluster_ids[closest_survivor->id] = num_clusters;
        closest_survivor = find_closest_survivor(closest_survivor, survivors, num_survivors);
      }
    }
  }

  // Print the results
  printf("Number of clusters: %d\n", num_clusters);
  for (int i = 0; i < num_survivors; i++) {
    printf("Survivor %d is in cluster %d\n", survivors[i].id, cluster_ids[i]);
  }
}

// Main function
int main() {
  // Initialize the survivors' shelters
  struct Shelter shelters[5] = {
    {100, 100},
    {200, 200},
    {300, 300},
    {400, 400},
    {500, 500}
  };

  // Initialize the survivors
  struct Survivor survivors[5];
  for (int i = 0; i < 5; i++) {
    survivors[i].shelter = &shelters[i];
    survivors[i].id = i;
  }

  // Perform the clustering algorithm
  cluster_survivors(survivors, 5);

  return 0;
}