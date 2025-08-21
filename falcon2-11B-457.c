//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int data;
    int cluster;
} ClusterData;

int partition(int* data, int left, int right, int pivot_index) {
    int pivot = data[pivot_index];
    int i = left;
    int j = right;

    while (i < j) {
        while (data[i] < pivot) i++;
        while (data[j] > pivot) j--;
        if (i < j) {
            int temp = data[i];
            data[i] = data[j];
            data[j] = temp;
        }
    }
    int temp = data[left];
    data[left] = data[j];
    data[j] = temp;

    return j;
}

void quick_sort(int* data, int left, int right) {
    if (left < right) {
        int partition_index = partition(data, left, right, rand() % (right - left + 1) + left);
        quick_sort(data, left, partition_index - 1);
        quick_sort(data, partition_index + 1, right);
    }
}

void initialize_cluster(ClusterData* cluster, int n) {
    for (int i = 0; i < n; i++) {
        cluster[i].data = rand() % 100;
        cluster[i].cluster = rand() % 4;
    }
}

void print_cluster(ClusterData* cluster, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", cluster[i].data);
        if ((i + 1) % 4 == 0) printf("\n");
    }
    printf("\n");
}

void k_means(ClusterData* cluster, int k, int max_iterations) {
    srand(time(0));
    int n = sizeof(cluster) / sizeof(ClusterData);
    int iter = 0;

    while (iter < max_iterations) {
        quick_sort(cluster, 0, n - 1);
        int sum_data = 0;
        for (int i = 0; i < k; i++) {
            sum_data += cluster[i].data;
        }

        for (int i = 0; i < n; i++) {
            int index = rand() % k;
            cluster[i].cluster = index;
            sum_data -= cluster[i].data;
            sum_data += cluster[index].data;
            cluster[index].data += cluster[i].data;
        }

        iter++;
        printf("Iteration %d\n", iter);
        print_cluster(cluster, n);
    }
}

int main() {
    ClusterData cluster[100];
    initialize_cluster(cluster, 100);

    k_means(cluster, 4, 100);

    return 0;
}