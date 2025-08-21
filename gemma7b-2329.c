//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTER_NUM 10

typedef struct Cluster {
    int idx;
    double avg_distance;
    struct Cluster* next;
} Cluster;

Cluster* insert_cluster(Cluster* head, int idx, double avg_distance) {
    Cluster* new_node = (Cluster*)malloc(sizeof(Cluster));
    new_node->idx = idx;
    new_node->avg_distance = avg_distance;
    new_node->next = NULL;

    if (head == NULL) {
        head = new_node;
    } else {
        head->next = new_node;
    }

    return head;
}

double calculate_distance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int main() {
    // Sample data
    int x[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
    int y[] = {2, 4, 6, 8, 10, 12, 14, 16, 18, 20};

    // Create a linked list of clusters
    Cluster* head = NULL;

    // Calculate the distance between each point and the center of the cluster
    for (int i = 0; i < 10; i++) {
        double avg_distance = 0.0;
        for (int j = 0; j < MAX_CLUSTER_NUM; j++) {
            if (j != i) {
                avg_distance += calculate_distance(x[i], y[i], x[j], y[j]);
            }
        }
        avg_distance /= MAX_CLUSTER_NUM - 1;
        insert_cluster(head, i, avg_distance);
    }

    // Print the cluster information
    Cluster* current = head;
    while (current) {
        printf("Index: %d, Average Distance: %.2lf\n", current->idx, current->avg_distance);
        current = current->next;
    }

    return 0;
}