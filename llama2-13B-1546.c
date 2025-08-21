//LLAMA2-13B DATASET v1.0 Category: Data mining ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define DATASET_SIZE 10000

// Structure to represent a data point
typedef struct {
    int age;
    int income;
    char gender;
} data_point;

// Function to generate a random dataset
void generate_dataset(data_point *dataset, int size) {
    srand(time(NULL));
    for (int i = 0; i < size; i++) {
        dataset[i].age = rand() % 100;
        dataset[i].income = rand() % 10000;
        dataset[i].gender = 'M' + (rand() % 2);
    }
}

// Function to perform k-means clustering
void kmeans_clustering(data_point *dataset, int size, int k) {
    int i, j;
    data_point *centroids;
    double sum[k];

    // Initialize centroids
    for (i = 0; i < k; i++) {
        centroids[i].age = 0;
        centroids[i].income = 0;
        centroids[i].gender = 'M';
    }

    // Calculate the sum of distances
    for (i = 0; i < size; i++) {
        for (j = 0; j < k; j++) {
            sum[j] += pow(dataset[i].age - centroids[j].age, 2);
            sum[j] += pow(dataset[i].income - centroids[j].income, 2);
            sum[j] += pow(dataset[i].gender - centroids[j].gender, 2);
        }
    }

    // Calculate the mean of the distances
    for (j = 0; j < k; j++) {
        centroids[j].age = sum[j] / size;
        centroids[j].income = sum[j] / size;
        centroids[j].gender = sum[j] / size;
    }
}

// Function to visualize the clusters
void visualize_clusters(data_point *dataset, int size, int k) {
    int i, j;
    data_point *centroids;
    double sum[k];

    // Calculate the sum of distances
    for (i = 0; i < size; i++) {
        for (j = 0; j < k; j++) {
            sum[j] += pow(dataset[i].age - centroids[j].age, 2);
            sum[j] += pow(dataset[i].income - centroids[j].income, 2);
            sum[j] += pow(dataset[i].gender - centroids[j].gender, 2);
        }
    }

    // Calculate the mean of the distances
    for (j = 0; j < k; j++) {
        centroids[j].age = sum[j] / size;
        centroids[j].income = sum[j] / size;
        centroids[j].gender = sum[j] / size;
    }

    // Plot the clusters
    for (i = 0; i < size; i++) {
        if (pow(dataset[i].age - centroids[0].age, 2) +
                pow(dataset[i].income - centroids[0].income, 2) +
                pow(dataset[i].gender - centroids[0].gender, 2) <
                pow(centroids[1].age - centroids[0].age, 2) +
                pow(centroids[1].income - centroids[0].income, 2) +
                pow(centroids[1].gender - centroids[0].gender, 2)) {
            printf("Data point %d belongs to cluster %d\n", i, 0);
        } else if (pow(dataset[i].age - centroids[1].age, 2) +
                   pow(dataset[i].income - centroids[1].income, 2) +
                   pow(dataset[i].gender - centroids[1].gender, 2) <
                   pow(centroids[0].age - centroids[1].age, 2) +
                   pow(centroids[0].income - centroids[1].income, 2) +
                   pow(centroids[0].gender - centroids[1].gender, 2)) {
            printf("Data point %d belongs to cluster %d\n", i, 1);
        } else {
            printf("Data point %d does not belong to any cluster\n", i);
        }
    }
}

int main() {
    srand(time(NULL));

    // Generate a random dataset
    data_point dataset[DATASET_SIZE];
    generate_dataset(dataset, DATASET_SIZE);

    // Perform k-means clustering
    int k = 2;
    kmeans_clustering(dataset, DATASET_SIZE, k);

    // Visualize the clusters
    visualize_clusters(dataset, DATASET_SIZE, k);

    return 0;
}