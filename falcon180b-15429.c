//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_PLANES 10
#define MAX_BAG_TYPES 5

typedef struct {
    int id;
    int weight;
    int fragility;
    int destination;
} Bag;

typedef struct {
    int id;
    int capacity;
    int num_bags;
} Plane;

typedef struct {
    int id;
    int num_planes;
} Airport;

void generate_bags(Bag bags[], int num_bags) {
    srand(time(NULL));
    for (int i = 0; i < num_bags; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % 50 + 1;
        bags[i].fragility = rand() % 3 + 1;
        bags[i].destination = rand() % MAX_BAG_TYPES + 1;
    }
}

void generate_planes(Plane planes[], int num_planes) {
    for (int i = 0; i < num_planes; i++) {
        planes[i].id = i + 1;
        planes[i].capacity = rand() % 500 + 1;
        planes[i].num_bags = 0;
    }
}

void assign_bags(Bag bags[], Plane planes[], int num_bags, int num_planes) {
    for (int i = 0; i < num_bags; i++) {
        int j = rand() % num_planes;
        while (planes[j].num_bags >= planes[j].capacity)
            j = (j + 1) % num_planes;
        planes[j].num_bags++;
        bags[i].destination = planes[j].id;
    }
}

void unload_bags(Bag bags[], Plane planes[], int num_bags, int num_planes) {
    for (int i = 0; i < num_bags; i++) {
        int j = -1;
        for (int k = 0; k < num_planes; k++) {
            if (planes[k].id == bags[i].destination) {
                j = k;
                break;
            }
        }
        if (j!= -1) {
            planes[j].num_bags--;
        }
    }
}

int main() {
    Airport airport;
    airport.num_planes = rand() % MAX_PLANES + 1;
    Plane planes[MAX_PLANES];
    generate_planes(planes, airport.num_planes);

    int num_bags = rand() % MAX_BAGS + 1;
    Bag bags[num_bags];
    generate_bags(bags, num_bags);

    assign_bags(bags, planes, num_bags, airport.num_planes);

    unload_bags(bags, planes, num_bags, airport.num_planes);

    return 0;
}