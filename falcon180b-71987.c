//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_PLANES 5
#define NUM_DESTINATIONS 10

typedef struct {
    char name[50];
    int destination;
} Passenger;

typedef struct {
    int num_bags;
    int *destinations;
} Plane;

void generate_passengers(Passenger passengers[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        sprintf(passengers[i].name, "Passenger %d", i + 1);
        passengers[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void generate_planes(Plane planes[]) {
    for (int i = 0; i < NUM_PLANES; i++) {
        planes[i].num_bags = rand() % 50 + 1;
        planes[i].destinations = malloc(planes[i].num_bags * sizeof(int));
        for (int j = 0; j < planes[i].num_bags; j++) {
            planes[i].destinations[j] = rand() % NUM_DESTINATIONS + 1;
        }
    }
}

void print_passengers(Passenger passengers[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Name: %s, Destination: %d\n", passengers[i].name, passengers[i].destination);
    }
}

void print_planes(Plane planes[]) {
    for (int i = 0; i < NUM_PLANES; i++) {
        printf("Plane %d has %d bags going to the following destinations:\n", i + 1, planes[i].num_bags);
        for (int j = 0; j < planes[i].num_bags; j++) {
            printf("%d ", planes[i].destinations[j]);
        }
        printf("\n");
    }
}

int main() {
    srand(time(NULL));

    Passenger passengers[NUM_BAGS];
    generate_passengers(passengers);

    Plane planes[NUM_PLANES];
    generate_planes(planes);

    printf("Passengers:\n");
    print_passengers(passengers);

    printf("\nPlanes:\n");
    print_planes(planes);

    return 0;
}