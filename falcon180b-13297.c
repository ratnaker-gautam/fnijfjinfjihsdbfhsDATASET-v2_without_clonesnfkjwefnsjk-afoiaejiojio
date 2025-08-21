//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10
#define MAX_BAGGAGES 50

typedef struct {
    int id;
    int weight;
    int status;
    int plane_id;
} Baggage;

typedef struct {
    int id;
    int capacity;
    int num_baggage;
} Plane;

void init_baggage(Baggage *baggage, int id, int weight) {
    baggage->id = id;
    baggage->weight = weight;
    baggage->status = 0;
    baggage->plane_id = -1;
}

void init_plane(Plane *plane, int id, int capacity) {
    plane->id = id;
    plane->capacity = capacity;
    plane->num_baggage = 0;
}

int compare_weight(const void *a, const void *b) {
    Baggage *baggage_a = (Baggage *)a;
    Baggage *baggage_b = (Baggage *)b;

    return baggage_b->weight - baggage_a->weight;
}

int compare_plane_capacity(const void *a, const void *b) {
    Plane *plane_a = (Plane *)a;
    Plane *plane_b = (Plane *)b;

    return plane_b->capacity - plane_a->capacity;
}

void print_baggage(Baggage *baggage) {
    printf("Baggage %d: weight %d, status %d, plane %d\n",
           baggage->id, baggage->weight, baggage->status, baggage->plane_id);
}

void print_plane(Plane *plane) {
    printf("Plane %d: capacity %d, num baggage %d\n",
           plane->id, plane->capacity, plane->num_baggage);
}

int main() {
    srand(time(NULL));

    Baggage baggage[MAX_BAGS];
    Plane plane[MAX_PLANES];

    int num_baggage = 0;
    int num_plane = 0;

    for (int i = 0; i < MAX_BAGS; i++) {
        int weight = rand() % 101;
        init_baggage(&baggage[i], i, weight);
        num_baggage++;
    }

    for (int i = 0; i < MAX_PLANES; i++) {
        int capacity = rand() % 501;
        init_plane(&plane[i], i, capacity);
        num_plane++;
    }

    qsort(baggage, num_baggage, sizeof(Baggage), compare_weight);
    qsort(plane, num_plane, sizeof(Plane), compare_plane_capacity);

    for (int i = 0; i < num_baggage; i++) {
        print_baggage(&baggage[i]);
    }

    for (int i = 0; i < num_plane; i++) {
        print_plane(&plane[i]);
    }

    return 0;
}