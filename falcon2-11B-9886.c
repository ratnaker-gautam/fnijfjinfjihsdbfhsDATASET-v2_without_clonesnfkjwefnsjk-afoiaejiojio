//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

int main() {
    srand(time(NULL)); // seed the random number generator

    // define the number of data points and clusters
    int num_data = 100;
    int num_clusters = 3;

    // create an array to store the data points
    int data[num_data][2];

    // generate random data points
    for (int i = 0; i < num_data; i++) {
        data[i][0] = rand() % 100;
        data[i][1] = rand() % 100;
    }

    // initialize centroids randomly
    int centroids[num_clusters][2];
    for (int i = 0; i < num_clusters; i++) {
        centroids[i][0] = rand() % 100;
        centroids[i][1] = rand() % 100;
    }

    // perform k-means clustering
    int assignments[num_data];
    int num_iterations = 100;
    for (int i = 0; i < num_iterations; i++) {
        // calculate the distances between data points and centroids
        for (int j = 0; j < num_data; j++) {
            int min_dist = 1000000;
            int min_cluster = -1;
            for (int k = 0; k < num_clusters; k++) {
                int dist = sqrt(pow(data[j][0] - centroids[k][0], 2) + pow(data[j][1] - centroids[k][1], 2));
                if (dist < min_dist) {
                    min_dist = dist;
                    min_cluster = k;
                }
            }
            assignments[j] = min_cluster;
        }

        // update the centroids
        for (int k = 0; k < num_clusters; k++) {
            int num_points = 0;
            int sum_x = 0;
            int sum_y = 0;
            for (int j = 0; j < num_data; j++) {
                if (assignments[j] == k) {
                    num_points++;
                    sum_x += data[j][0];
                    sum_y += data[j][1];
                }
            }
            centroids[k][0] = sum_x / num_points;
            centroids[k][1] = sum_y / num_points;
        }
    }

    // output the assignments and centroids
    printf("Assignments:\n");
    for (int j = 0; j < num_data; j++) {
        printf("%d %d\n", assignments[j], data[j][0], data[j][1]);
    }
    printf("Centroids:\n");
    for (int k = 0; k < num_clusters; k++) {
        printf("(%d, %d)\n", centroids[k][0], centroids[k][1]);
    }

    return 0;
}