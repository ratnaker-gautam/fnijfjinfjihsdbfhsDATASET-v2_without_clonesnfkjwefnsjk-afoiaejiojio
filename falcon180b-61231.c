//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_PLANES 10
#define MAX_BAG_TYPES 5
#define MAX_BAG_TYPES_PER_PLANE 2

typedef struct {
    int id;
    int weight;
    int value;
    int destination;
    int plane_id;
    int plane_position;
} Bag;

typedef struct {
    int id;
    int capacity;
    int num_bags;
    Bag bags[MAX_BAGS];
} Plane;

int main() {
    srand(time(0));

    Plane planes[MAX_PLANES];
    for (int i = 0; i < MAX_PLANES; i++) {
        planes[i].id = i + 1;
        planes[i].capacity = rand() % 500 + 1000;
        planes[i].num_bags = 0;
    }

    int num_planes = 0;

    int num_bag_types = rand() % MAX_BAG_TYPES + 1;
    int bag_types[MAX_BAG_TYPES];
    for (int i = 0; i < num_bag_types; i++) {
        bag_types[i] = rand() % 10 + 1;
    }

    while (num_planes < MAX_PLANES) {
        int plane_id = rand() % MAX_PLANES + 1;
        if (planes[plane_id].num_bags < planes[plane_id].capacity) {
            int num_bag_types_per_plane = rand() % MAX_BAG_TYPES_PER_PLANE + 1;
            int bag_types_per_plane[MAX_BAG_TYPES_PER_PLANE];
            for (int j = 0; j < num_bag_types_per_plane; j++) {
                bag_types_per_plane[j] = bag_types[rand() % num_bag_types];
            }

            for (int j = 0; j < num_bag_types_per_plane; j++) {
                Bag bag;
                bag.id = rand() % MAX_BAGS + 1;
                bag.weight = rand() % 50 + 1;
                bag.value = rand() % 1000 + 1;
                bag.destination = rand() % 10 + 1;
                bag.plane_id = plane_id;
                bag.plane_position = planes[plane_id].num_bags;
                planes[plane_id].bags[planes[plane_id].num_bags++] = bag;
            }

            num_planes++;
        }
    }

    for (int i = 0; i < MAX_PLANES; i++) {
        printf("Plane %d:\n", i + 1);
        printf("  Capacity: %d kg\n", planes[i].capacity);
        printf("  Number of bags: %d\n", planes[i].num_bags);
        printf("  Bags:\n");
        for (int j = 0; j < planes[i].num_bags; j++) {
            printf("    %d: Weight %d kg, Value $%d, Destination %d\n",
                   planes[i].bags[j].id, planes[i].bags[j].weight, planes[i].bags[j].value, planes[i].bags[j].destination);
        }
    }

    return 0;
}