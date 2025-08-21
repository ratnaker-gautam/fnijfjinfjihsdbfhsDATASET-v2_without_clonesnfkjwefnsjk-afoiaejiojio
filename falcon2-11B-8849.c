//Falcon2-11B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_CLUSTERS 10

struct Cluster {
    int data;
    int size;
    struct Cluster *next;
};

struct Cluster *cluster[MAX_CLUSTERS];
int cluster_count = 0;

void initialize_clusters() {
    for (int i = 0; i < MAX_CLUSTERS; i++) {
        cluster[i] = NULL;
    }
}

void insert_data(int data) {
    struct Cluster *new_cluster = (struct Cluster *)malloc(sizeof(struct Cluster));
    new_cluster->data = data;
    new_cluster->size = 1;
    new_cluster->next = NULL;

    if (cluster_count == 0) {
        cluster[0] = new_cluster;
    } else {
        struct Cluster *curr = cluster[0];
        while (curr!= NULL && curr->data < data) {
            curr = curr->next;
        }

        if (curr == NULL) {
            cluster_count++;
            cluster[cluster_count - 1] = new_cluster;
        } else {
            struct Cluster *temp = curr->next;
            curr->next = new_cluster;
            new_cluster->next = temp;
        }
    }

    cluster_count++;
}

void print_clusters() {
    for (int i = 0; i < cluster_count; i++) {
        printf("Cluster %d: ", i);
        struct Cluster *curr = cluster[i];
        while (curr!= NULL) {
            printf("%d ", curr->data);
            curr = curr->next;
        }
        printf("\n");
    }
}

void free_clusters() {
    for (int i = 0; i < cluster_count; i++) {
        struct Cluster *curr = cluster[i];
        while (curr!= NULL) {
            struct Cluster *temp = curr;
            curr = curr->next;
            free(temp);
        }
    }
    cluster_count = 0;
}

int main() {
    initialize_clusters();

    insert_data(10);
    insert_data(20);
    insert_data(30);
    insert_data(40);
    insert_data(50);
    insert_data(60);
    insert_data(70);
    insert_data(80);
    insert_data(90);
    insert_data(100);

    print_clusters();

    free_clusters();

    return 0;
}