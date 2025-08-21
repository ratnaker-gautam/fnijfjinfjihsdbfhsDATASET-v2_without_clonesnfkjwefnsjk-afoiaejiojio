//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#define MAX_BAGS 100
#define MAX_FLIGHTS 10

typedef struct {
    int id;
    char destination[20];
} Flight;

typedef struct {
    int id;
    int weight;
} Bag;

typedef struct {
    Flight flight;
    Bag bags[MAX_BAGS];
    int num_bags;
} Plane;

Plane planes[MAX_FLIGHTS];

void print_flight(Flight f) {
    printf("Flight %d to %s\n", f.id, f.destination);
}

void print_plane(Plane p) {
    print_flight(p.flight);
    printf("Baggage:\n");
    for (int i = 0; i < p.num_bags; i++) {
        printf("Bag %d: weight %d\n", i + 1, p.bags[i].weight);
    }
}

void assign_bags(Plane *p, int num_bags) {
    srand(time(NULL));
    for (int i = 0; i < num_bags; i++) {
        p->bags[i].id = i + 1;
        p->bags[i].weight = rand() % 50 + 1;
    }
    p->num_bags = num_bags;
}

int main() {
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        Flight f;
        f.id = i + 1;
        strcpy(f.destination, "Paris");
        planes[i] = (Plane){f, {0}};
    }

    int num_bags;
    printf("Enter number of bags for each flight:\n");
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        scanf("%d", &num_bags);
        assign_bags(&planes[i], num_bags);
    }

    printf("\nPlane loading status:\n");
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        print_plane(planes[i]);
    }

    return 0;
}