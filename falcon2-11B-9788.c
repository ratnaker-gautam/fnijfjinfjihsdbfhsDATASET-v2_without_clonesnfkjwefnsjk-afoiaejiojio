//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: brave
#include<stdio.h>
#include<stdlib.h>
#include<time.h>
#include<string.h>

int main() {
    // generate random data
    int data[] = {2, 3, 5, 7, 9, 11, 13, 15, 17, 19};
    int n = sizeof(data) / sizeof(data[0]);
    int k = 2; // number of clusters

    // initialize centroids randomly
    int centroids[k];
    for(int i=0; i<k; i++) {
        centroids[i] = data[rand() % n];
    }

    // perform clustering algorithm
    int clusters[k];
    for(int i=0; i<k; i++) {
        clusters[i] = -1;
    }

    for(int i=0; i<n; i++) {
        int min_dist = 10000; // initialise minimum distance
        int min_index = -1; // initialise minimum cluster index

        for(int j=0; j<k; j++) {
            int dist = (int)sqrt((centroids[j] - data[i]) * (centroids[j] - data[i]));

            if(dist < min_dist) {
                min_dist = dist;
                min_index = j;
            }
        }

        clusters[min_index] = i;
    }

    // print clusters
    for(int i=0; i<k; i++) {
        printf("Cluster %d: ", i);
        for(int j=0; j<n; j++) {
            if(clusters[i] == j) {
                printf("%d ", data[j]);
            }
        }
        printf("\n");
    }

    return 0;
}