//MISTRAL-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#define MAX_CLUSTERS 10
#define MAX_DIM 10
#define MAX_DATA_POINTS 100

typedef struct {
    double data[MAX_DIM];
    int cluster;
} DataPoint;

double euclidean_distance(double x1[], double x2[], int dim) {
    double distance = 0;
    for (int i = 0; i < dim; i++) {
        distance += pow(x1[i] - x2[i], 2);
    }
    distance = sqrt(distance);
    return distance;
}

void initialize_clusters(DataPoint data_points[], int num_points, int num_clusters, int clusters[]) {
    int i, j, max_distance_index, max_distance_index2;
    double max_distance, max_distance2;
    double centroid1[MAX_DIM], centroid2[MAX_DIM];

    for (i = 0; i < num_clusters; i++) {
        clusters[i] = i;
    }

    for (i = 0; i < num_clusters; i++) {
        max_distance = -1;
        max_distance_index = -1;

        for (j = 0; j < num_points; j++) {
            if (data_points[j].cluster < 0) {
                memcpy(centroid1, data_points[j].data, MAX_DIM * sizeof(double));
                for (int k = j + 1; k < num_points; k++) {
                    memcpy(centroid2, data_points[k].data, MAX_DIM * sizeof(double));
                    double d = euclidean_distance(centroid1, centroid2, MAX_DIM);
                    if (max_distance < 0 || d > max_distance) {
                        max_distance = d;
                        max_distance_index = j;
                        max_distance_index2 = k;
                    }
                }
            }
        }

        data_points[max_distance_index].cluster = i;
        data_points[max_distance_index2].cluster = i;

        for (j = 0; j < num_points; j++) {
            if (data_points[j].cluster < 0) {
                double d = euclidean_distance(data_points[j].data, centroid1, MAX_DIM);
                if (d < max_distance) {
                    data_points[j].cluster = i;
                }
            }
        }
    }
}

int main() {
    int num_points = 50;
    int num_clusters = 3;
    DataPoint data_points[MAX_DATA_POINTS];
    int clusters[MAX_CLUSTERS];

    for (int i = 0; i < num_points; i++) {
        for (int j = 0; j < MAX_DIM; j++) {
            data_points[i].data[j] = (double) rand() / RAND_MAX;
        }
    }

    initialize_clusters(data_points, num_points, num_clusters, clusters);

    for (int i = 0; i < num_points; i++) {
        printf("Data point %d belongs to cluster %d\n", i, data_points[i].cluster);
    }

    return 0;
}