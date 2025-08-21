//GEMINI-pro DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: lively
// Let's imagine we're in a bustling city with people of different ages, incomes, and lifestyles.
// We want to group them into clusters to better understand their commonalities.

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Each person is represented by a point in a 3D space.
typedef struct {
    int age;
    int income;
    int lifestyle;
} Person;

// The city is represented as an array of people.
Person city[] = {
    {25, 50000, 1}, // Young, middle-income, urban
    {35, 75000, 2}, // Middle-aged, high-income, suburban
    {45, 100000, 3}, // Older, affluent, rural
    {20, 25000, 1}, // Young, low-income, urban
    {30, 50000, 2}, // Middle-aged, middle-income, suburban
    {40, 75000, 3}, // Older, high-income, rural
};

// The number of people in the city.
#define NUM_PEOPLE (sizeof(city) / sizeof(Person))

// A cluster is represented by a centroid and a list of members.
typedef struct {
    Person centroid;
    Person* members[NUM_PEOPLE];
    int num_members;
} Cluster;

// The number of clusters.
#define NUM_CLUSTERS 3

// The set of all clusters in the city.
Cluster clusters[NUM_CLUSTERS];

// Euclidean distance between two people.
double distance(Person a, Person b) {
    return sqrt(pow(a.age - b.age, 2) + pow(a.income - b.income, 2) + pow(a.lifestyle - b.lifestyle, 2));
}

// Initialize the clusters with random centroids.
void init_clusters() {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        clusters[i].centroid = city[rand() % NUM_PEOPLE];
        clusters[i].num_members = 0;
    }
}

// Assign each person to the closest cluster.
void assign_members() {
    for (int i = 0; i < NUM_PEOPLE; i++) {
        double min_distance = INFINITY;
        int closest_cluster = -1;
        for (int j = 0; j < NUM_CLUSTERS; j++) {
            double distance_to_centroid = distance(city[i], clusters[j].centroid);
            if (distance_to_centroid < min_distance) {
                min_distance = distance_to_centroid;
                closest_cluster = j;
            }
        }
        clusters[closest_cluster].members[clusters[closest_cluster].num_members++] = &city[i];
    }
}

// Recalculate the centroid of each cluster.
void update_centroids() {
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        clusters[i].centroid.age = 0;
        clusters[i].centroid.income = 0;
        clusters[i].centroid.lifestyle = 0;
        for (int j = 0; j < clusters[i].num_members; j++) {
            clusters[i].centroid.age += clusters[i].members[j]->age;
            clusters[i].centroid.income += clusters[i].members[j]->income;
            clusters[i].centroid.lifestyle += clusters[i].members[j]->lifestyle;
        }
        clusters[i].centroid.age /= clusters[i].num_members;
        clusters[i].centroid.income /= clusters[i].num_members;
        clusters[i].centroid.lifestyle /= clusters[i].num_members;
    }
}

// Main clustering loop.
int main() {
    init_clusters();
    for (int i = 0; i < 10; i++) { // Run the clustering algorithm for 10 iterations
        assign_members();
        update_centroids();
    }

    // Print the final clusters.
    for (int i = 0; i < NUM_CLUSTERS; i++) {
        printf("Cluster %d:\n", i + 1);
        for (int j = 0; j < clusters[i].num_members; j++) {
            printf("  %d years old, %d income, %d lifestyle\n", clusters[i].members[j]->age, clusters[i].members[j]->income, clusters[i].members[j]->lifestyle);
        }
        printf("\n");
    }

    return 0;
}