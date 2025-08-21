//Gemma-7B DATASET v1.0 Category: Clustering Algorithm Implementation ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX 100

typedef struct DataPoint {
    int x;
    int y;
    struct DataPoint* next;
} DataPoint;

void cluster(DataPoint* head) {
    // Calculate the centroid of each cluster.
    DataPoint* current = head;
    while (current) {
        int total_x = 0;
        int total_y = 0;
        int num_points = 0;
        DataPoint* traverse = current;
        while (traverse) {
            total_x += traverse->x;
            total_y += traverse->y;
            num_points++;
            traverse = traverse->next;
        }
        int centroid_x = total_x / num_points;
        int centroid_y = total_y / num_points;

        // Move each point to the centroid.
        traverse = current;
        while (traverse) {
            int distance = sqrt(pow(traverse->x - centroid_x, 2) + pow(traverse->y - centroid_y, 2));
            traverse->x -= distance * (centroid_x - traverse->x) / num_points;
            traverse->y -= distance * (centroid_y - traverse->y) / num_points;
            traverse = traverse->next;
        }
    }

    // Print the clustered data points.
    current = head;
    while (current) {
        printf("(%d, %d)\n", current->x, current->y);
        current = current->next;
    }
}

int main() {
    DataPoint* head = NULL;
    head = malloc(sizeof(DataPoint));
    head->x = 1;
    head->y = 2;
    head->next = malloc(sizeof(DataPoint));
    head->next->x = 3;
    head->next->y = 4;
    head->next->next = malloc(sizeof(DataPoint));
    head->next->next->x = 5;
    head->next->next->y = 6;

    cluster(head);

    return 0;
}