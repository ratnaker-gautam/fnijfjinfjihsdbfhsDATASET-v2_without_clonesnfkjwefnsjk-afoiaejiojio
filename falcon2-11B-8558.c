//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

#define N 10

struct data {
    int x;
    int y;
};

struct cluster {
    int data_count;
    struct data* data_array;
};

void generate_data(struct data* data, int n) {
    srand(time(NULL));

    for (int i = 0; i < n; i++) {
        data[i].x = (rand() % 100) + 1;
        data[i].y = (rand() % 100) + 1;
    }
}

void print_data(struct data* data, int n) {
    for (int i = 0; i < n; i++) {
        printf("(%d, %d)\n", data[i].x, data[i].y);
    }
}

void k_means_clustering(struct data* data, int k, struct cluster* clusters) {
    int i, j;
    int cluster_size = 0;
    struct data* centroid;

    for (i = 0; i < k; i++) {
        clusters[i].data_count = 0;
        clusters[i].data_array = NULL;
    }

    for (i = 0; i < N; i++) {
        int min_distance = 1000000;
        int min_index = -1;

        for (j = 0; j < k; j++) {
            int distance = sqrt(pow(data[i].x - clusters[j].data_array[clusters[j].data_count].x, 2) + pow(data[i].y - clusters[j].data_array[clusters[j].data_count].y, 2));

            if (distance < min_distance) {
                min_distance = distance;
                min_index = j;
            }
        }

        clusters[min_index].data_count++;
        clusters[min_index].data_array[clusters[min_index].data_count] = data[i];
    }
}

void print_clusters(struct cluster* clusters, int k) {
    for (int i = 0; i < k; i++) {
        printf("Cluster %d:\n", i);
        for (int j = 0; j < clusters[i].data_count; j++) {
            printf("(%d, %d)\n", clusters[i].data_array[j].x, clusters[i].data_array[j].y);
        }
    }
}

int main() {
    struct data data[N];
    struct cluster clusters[N];

    generate_data(data, N);
    print_data(data, N);

    k_means_clustering(data, 3, clusters);
    print_clusters(clusters, 3);

    return 0;
}