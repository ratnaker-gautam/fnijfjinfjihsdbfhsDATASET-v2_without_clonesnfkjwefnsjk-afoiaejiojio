//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10
#define MAX_BAG_TYPES 4
#define MAX_BAG_SIZE 4

typedef struct {
    int id;
    int destination;
    int size;
    int type;
} Bag;

typedef struct {
    int id;
    int capacity;
    int num_bags;
} Plane;

void generate_random_bag(Bag* bag) {
    bag->id = rand() % MAX_BAGS;
    bag->destination = rand() % MAX_PLANES;
    bag->size = rand() % MAX_BAG_SIZE;
    bag->type = rand() % MAX_BAG_TYPES;
}

void print_bag(Bag bag) {
    printf("Bag ID: %d, Destination: %d, Size: %d, Type: %d\n", bag.id, bag.destination, bag.size, bag.type);
}

void generate_random_plane(Plane* plane) {
    plane->id = rand() % MAX_PLANES;
    plane->capacity = rand() % MAX_BAG_SIZE;
    plane->num_bags = 0;
}

void print_plane(Plane plane) {
    printf("Plane ID: %d, Capacity: %d, Num Bags: %d\n", plane.id, plane.capacity, plane.num_bags);
}

int is_bag_valid(Bag bag, Plane plane) {
    if (bag.size > plane.capacity) {
        return 0;
    }
    return 1;
}

int main() {
    srand(time(NULL));

    Bag bags[MAX_BAGS];
    Plane planes[MAX_PLANES];

    int i, j;
    for (i = 0; i < MAX_BAGS; i++) {
        generate_random_bag(&bags[i]);
    }

    for (i = 0; i < MAX_PLANES; i++) {
        generate_random_plane(&planes[i]);
    }

    int num_matched_bags = 0;

    for (i = 0; i < MAX_BAGS; i++) {
        for (j = 0; j < MAX_PLANES; j++) {
            if (is_bag_valid(bags[i], planes[j])) {
                planes[j].num_bags++;
                num_matched_bags++;
                break;
            }
        }
    }

    printf("Number of matched bags: %d\n", num_matched_bags);

    return 0;
}