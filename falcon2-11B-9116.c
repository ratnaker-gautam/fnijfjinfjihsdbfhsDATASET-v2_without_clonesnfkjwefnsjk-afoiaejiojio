//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 5

void print_matrix(int matrix[5][5], int rows, int cols) {
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            printf("%d ", matrix[i][j]);
        }
        printf("\n");
    }
}

double calculate_distance(int x1, int y1, int x2, int y2) {
    return sqrt(pow((x2 - x1), 2) + pow((y2 - y1), 2));
}

void k_means_clustering(int dataset[5][5], int k) {
    int i, j;
    int clusters[MAX_CLUSTERS][2]; // cluster center coordinates
    int cluster_count[MAX_CLUSTERS]; // count of points in each cluster
    double distances[MAX_CLUSTERS][MAX_CLUSTERS]; // distances between clusters

    // initialize cluster centers randomly
    for (i = 0; i < k; i++) {
        clusters[i][0] = (rand() % 5) + 1;
        clusters[i][1] = (rand() % 5) + 1;
        distances[i][i] = 0.0;
    }

    // assign points to clusters
    for (i = 0; i < k; i++) {
        cluster_count[i] = 0;
        distances[i][i] = 0.0;
    }

    for (i = 0; i < 5; i++) {
        for (j = 0; j < 5; j++) {
            double min_distance = 1000.0;
            int min_index = -1;
            for (int c = 0; c < k; c++) {
                double distance = calculate_distance(clusters[c][0], clusters[c][1], i, j);
                if (distance < min_distance) {
                    min_distance = distance;
                    min_index = c;
                }
            }
            cluster_count[min_index]++;
            distances[min_index][min_index] = min_distance;
        }
    }

    // update cluster centers
    for (i = 0; i < k; i++) {
        double sum_x = 0.0;
        double sum_y = 0.0;
        for (int c = 0; c < cluster_count[i]; c++) {
            sum_x += dataset[i][c];
            sum_y += dataset[i][c + 5];
        }
        clusters[i][0] = sum_x / cluster_count[i];
        clusters[i][1] = sum_y / cluster_count[i];
    }

    // print results
    printf("Cluster centers:\n");
    print_matrix(clusters, k, 2);
    printf("Cluster counts:\n");
    for (i = 0; i < k; i++) {
        printf("%d ", cluster_count[i]);
    }
    printf("\n");
    printf("Cluster distances:\n");
    print_matrix(distances, k, k);
}

int main() {
    int dataset[5][5] = {
        {1, 2, 3, 4, 5},
        {6, 7, 8, 9, 10},
        {11, 12, 13, 14, 15},
        {16, 17, 18, 19, 20},
        {21, 22, 23, 24, 25}
    };

    int k = 3;
    k_means_clustering(dataset, k);

    return 0;
}