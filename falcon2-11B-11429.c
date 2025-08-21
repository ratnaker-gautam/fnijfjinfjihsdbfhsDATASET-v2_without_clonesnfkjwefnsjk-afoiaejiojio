//Falcon2-11B DATASET v1.0 Category: Data mining ; Style: sophisticated
#include <stdio.h>
#include <math.h>
#include <stdlib.h>

int clustering(int points[], int num_points, int num_clusters) {
    int clusters[num_clusters];
    int distances[num_points * (num_points - 1) / 2];
    int dist, i, j;
    int min_dist = 1000;
    int min_index;

    for (i = 0; i < num_points; i++) {
        distances[i] = 1000;
    }

    for (i = 0; i < num_points; i++) {
        for (j = i + 1; j < num_points; j++) {
            dist = sqrt(pow(points[i] - points[j], 2));
            distances[i * (num_points - 1) / 2 + j] = dist;
        }
    }

    for (i = 0; i < num_clusters; i++) {
        clusters[i] = 0;
    }

    for (i = 0; i < num_points; i++) {
        for (j = 0; j < num_points - 1; j++) {
            dist = distances[i * (num_points - 1) / 2 + j];
            if (distances[i * (num_points - 1) / 2 + j] < distances[clusters[i] * (num_points - 1) / 2 + j]) {
                clusters[i] = j;
            }
        }
    }

    for (i = 0; i < num_clusters; i++) {
        if (clusters[i] == -1) {
            continue;
        }
        min_dist = 1000;
        min_index = -1;
        for (j = 0; j < num_points; j++) {
            if (j == i) {
                continue;
            }
            dist = distances[i * (num_points - 1) / 2 + j];
            if (dist < min_dist) {
                min_dist = dist;
                min_index = j;
            }
        }
        clusters[i] = min_index;
    }

    for (i = 0; i < num_clusters; i++) {
        printf("%d ", clusters[i]);
    }
    printf("\n");

    return clusters;
}

int main() {
    int points[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int num_points = sizeof(points) / sizeof(points[0]);
    int num_clusters = 3;
    int clusters = clustering(points, num_points, num_clusters);
    return 0;
}