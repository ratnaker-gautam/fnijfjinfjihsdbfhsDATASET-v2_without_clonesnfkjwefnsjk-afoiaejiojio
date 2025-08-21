//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10
#define MAX_DESTINATIONS 20

typedef struct {
    int id;
    char destination[20];
} Bag;

typedef struct {
    int id;
    char source[20];
    char destination[20];
    int num_bags;
} Plane;

Bag bags[MAX_BAGS];
Plane planes[MAX_PLANES];

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Destination %d", rand() % MAX_DESTINATIONS + 1);
    }
}

void generate_planes() {
    int i;
    for (i = 0; i < MAX_PLANES; i++) {
        planes[i].id = i + 1;
        sprintf(planes[i].source, "Source %d", rand() % MAX_DESTINATIONS + 1);
        sprintf(planes[i].destination, "Destination %d", rand() % MAX_DESTINATIONS + 1);
        planes[i].num_bags = rand() % 5 + 1;
    }
}

void print_bag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: %s\n", bag.destination);
}

void print_plane(Plane plane) {
    printf("Plane ID: %d\n", plane.id);
    printf("Source: %s\n", plane.source);
    printf("Destination: %s\n", plane.destination);
    printf("Number of bags: %d\n", plane.num_bags);
}

int main() {
    srand(time(NULL));

    generate_bags();
    generate_planes();

    int i;
    for (i = 0; i < MAX_PLANES; i++) {
        printf("Plane %d:\n", planes[i].id);
        print_plane(planes[i]);
        printf("\n");
    }

    return 0;
}