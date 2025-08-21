//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to calculate Euclidean distance between two points
double distance(double x1, double y1, double x2, double y2)
{
    return sqrt(pow((x1 - x2), 2) + pow((y1 - y2), 2));
}

// Function to calculate the number of clusters
int num_clusters(int n)
{
    return ceil(log(n) / log(2));
}

// Function to initialize cluster centers
void init_centers(int n, int k, double *centers)
{
    srand(time(0)); // Seed the random number generator with current time
    for (int i = 0; i < k; i++)
    {
        centers[i] = (double)rand() / RAND_MAX; // Generate a random center within the range of [0, 1]
    }
}

// Function to assign each data point to a cluster
void assign_clusters(int n, int k, double *centers, double *data, int *clusters)
{
    for (int i = 0; i < n; i++)
    {
        double min_dist = distance(centers[0], centers[1], data[i], data[i]);
        int min_cluster = 0;
        for (int j = 1; j < k; j++)
        {
            double dist = distance(centers[j], centers[j + 1], data[i], data[i]);
            if (dist < min_dist)
            {
                min_dist = dist;
                min_cluster = j;
            }
        }
        clusters[i] = min_cluster;
    }
}

// Function to update cluster centers
void update_centers(int n, int k, double *centers, double *data, int *clusters)
{
    for (int i = 0; i < k; i++)
    {
        centers[i] = 0;
        for (int j = 0; j < n; j++)
        {
            if (clusters[j] == i)
            {
                centers[i] += data[j];
            }
        }
        centers[i] /= n;
    }
}

// Function to perform k-means clustering
void kmeans(int n, int k, double *data, int *clusters)
{
    int i, j;
    double centers[k]; // Initialize cluster centers
    init_centers(n, k, centers); // Initialize cluster centers
    while (1)
    {
        assign_clusters(n, k, centers, data, clusters); // Assign each data point to a cluster
        update_centers(n, k, centers, data, clusters); // Update cluster centers
        if (num_clusters(n) == k) // Check if the number of clusters has converged
        {
            break;
        }
    }
}

int main()
{
    int n = 100; // Number of data points
    int k = 3; // Number of clusters
    double data[n][2]; // Data points
    int clusters[n]; // Cluster assignments
    srand(time(0)); // Seed the random number generator with current time
    for (int i = 0; i < n; i++)
    {
        data[i][0] = (double)rand() / RAND_MAX; // Generate a random x coordinate within the range of [0, 1]
        data[i][1] = (double)rand() / RAND_MAX; // Generate a random y coordinate within the range of [0, 1]
    }
    kmeans(n, k, data, clusters); // Perform k-means clustering
    for (int i = 0; i < n; i++)
    {
        printf("Data point %d belongs to cluster %d\n", i, clusters[i]);
    }
    return 0;
}