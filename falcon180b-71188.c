//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10
#define MAX_BAG_TYPES 5
#define MAX_BAG_COLORS 7
#define MAX_BAG_SIZES 4

typedef struct {
    int type;
    int color;
    int size;
} Bag;

typedef struct {
    int num_bags;
    Bag bags[MAX_BAGS];
} Plane;

void generate_random_bag(Bag *bag) {
    bag->type = rand() % MAX_BAG_TYPES;
    bag->color = rand() % MAX_BAG_COLORS;
    bag->size = rand() % MAX_BAG_SIZES;
}

void generate_random_plane(Plane *plane) {
    plane->num_bags = rand() % MAX_BAGS + 1;
    for (int i = 0; i < plane->num_bags; i++) {
        generate_random_bag(&plane->bags[i]);
    }
}

void print_bag(Bag bag) {
    printf("Type: %d, Color: %d, Size: %d\n", bag.type, bag.color, bag.size);
}

void print_plane(Plane plane) {
    printf("Number of bags: %d\n", plane.num_bags);
    for (int i = 0; i < plane.num_bags; i++) {
        print_bag(plane.bags[i]);
    }
}

int main() {
    srand(time(NULL));

    Plane planes[MAX_PLANES];
    for (int i = 0; i < MAX_PLANES; i++) {
        generate_random_plane(&planes[i]);
    }

    for (int i = 0; i < MAX_PLANES; i++) {
        print_plane(planes[i]);
    }

    return 0;
}