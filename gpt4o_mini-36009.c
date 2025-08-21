//GPT-4o-mini DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define MAX_CUSTOMERS 100
#define MAX_CLUSTERS 5
#define DIMENSIONS 2 // Dimensions for shopping behavior, e.g., frequency and amount spent

typedef struct {
    float data[DIMENSIONS];
} Customer;

typedef struct {
    float centroid[DIMENSIONS];
    int customer_count;
} Cluster;

Customer customers[MAX_CUSTOMERS];
Cluster clusters[MAX_CLUSTERS];
int num_customers, num_clusters;

// Function prototypes
void initialize_customers();
void initialize_clusters();
float calculate_distance(const float *a, const float *b);
void assign_clusters();
void update_centroids();
int has_converged();

int main() {
    srand(time(NULL));
    num_customers = 10; // Suppose we have 10 customers
    num_clusters = 3; // Suppose we want to form 3 clusters

    initialize_customers();
    initialize_clusters();
    
    int iterations = 0;
    while (iterations < 100) { // Limit iterations for safety
        assign_clusters();
        update_centroids();
        if (has_converged()) {
            break;
        }
        iterations++;
    }
    
    printf("Final Clusters:\n");
    for (int i = 0; i < num_clusters; i++) {
        printf("Cluster %d: Centroid(%.2f, %.2f), Customers: %d\n", 
                i+1, clusters[i].centroid[0], clusters[i].centroid[1], clusters[i].customer_count);
    }

    return 0;
}

void initialize_customers() {
    for (int i = 0; i < num_customers; i++) {
        // Randomly generate shopping behavior
        customers[i].data[0] = (float)(rand() % 100); // Shopping frequency
        customers[i].data[1] = (float)(rand() % 300); // Amount spent
    }

    // Print generated customers
    printf("Generated Customers:\n");
    for (int i = 0; i < num_customers; i++) {
        printf("Customer %d: (%.2f, %.2f)\n", i+1, customers[i].data[0], customers[i].data[1]);
    }
}

void initialize_clusters() {
    for (int i = 0; i < num_clusters; i++) {
        // Randomly initialize cluster centroids
        clusters[i].centroid[0] = (float)(rand() % 100);
        clusters[i].centroid[1] = (float)(rand() % 300);
        clusters[i].customer_count = 0;
    }
}

float calculate_distance(const float *a, const float *b) {
    return sqrt(pow(a[0] - b[0], 2) + pow(a[1] - b[1], 2));
}

void assign_clusters() {
    for (int i = 0; i < num_clusters; i++) {
        clusters[i].customer_count = 0; // Reset customer count
    }

    for (int i = 0; i < num_customers; i++) {
        float min_distance = calculate_distance(customers[i].data, clusters[0].centroid);
        int cluster_index = 0;

        for (int j = 1; j < num_clusters; j++) {
            float distance = calculate_distance(customers[i].data, clusters[j].centroid);
            if (distance < min_distance) {
                min_distance = distance;
                cluster_index = j;
            }
        }
        clusters[cluster_index].customer_count++;
    }
}

void update_centroids() {
    for (int i = 0; i < num_clusters; i++) {
        float sum_x = 0.0, sum_y = 0.0;
        int count = clusters[i].customer_count;

        for (int j = 0; j < num_customers; j++) {
            float distance = calculate_distance(customers[j].data, clusters[i].centroid);
            if (distance < 10.0) { // Check if customer belongs to this cluster
                sum_x += customers[j].data[0];
                sum_y += customers[j].data[1];
            }
        }

        if (count > 0) {
            clusters[i].centroid[0] = sum_x / count;
            clusters[i].centroid[1] = sum_y / count;
        }
    }
}

int has_converged() {
    // Placeholder for convergence logic; assumes convergence if customer counts are stable
    static int previous_counts[MAX_CLUSTERS] = {0};
    for (int i = 0; i < num_clusters; i++) {
        if (previous_counts[i] != clusters[i].customer_count) {
            previous_counts[i] = clusters[i].customer_count;
            return 0; // Not converged
        }
    }
    return 1; // Converged
}