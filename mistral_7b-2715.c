//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 50

typedef struct {
    char flight_number[5];
    int num_passengers;
} Flight;

typedef struct {
    char bag_id[10];
    char owner[20];
    char destination[3];
} Bag;

typedef struct {
    Flight flight;
    Bag bags[MAX_BAGS];
    int num_bags;
} Plane;

typedef struct {
    char airport_code[3];
    Plane planes[MAX_FLIGHTS];
    int num_planes;
} Airport;

void scan_bags(Bag *bags, int num_bags, char *dest) {
    for (int i = 0; i < num_bags; i++) {
        strcpy(bags[i].destination, dest);
        printf("Scanning bag %s for %s\n", bags[i].bag_id, bags[i].owner);
    }
}

void load_plane(Plane *plane, char *flight_number, char *destination) {
    strcpy(plane->flight.flight_number, flight_number);
    scan_bags(plane->bags, MAX_BAGS, destination);
}

void add_plane(Airport *airport, Plane plane) {
    airport->planes[airport->num_planes] = plane;
    airport->num_planes++;
}

void handle_baggage(Airport *airport) {
    for (int i = 0; i < airport->num_planes; i++) {
        Plane plane = airport->planes[i];
        printf("\nHandling bags for flight %s\n", plane.flight.flight_number);
        for (int j = 0; j < plane.num_bags; j++) {
            Bag bag = plane.bags[j];
            printf("Sending bag %s to %s\n", bag.bag_id, bag.destination);
        }
    }
}

int main() {
    Airport airport;
    strcpy(airport.airport_code, "C");

    Plane plane1;
    load_plane(&plane1, "CA123", "B");
    add_plane(&airport, plane1);

    Plane plane2;
    load_plane(&plane2, "CB456", "A");
    add_plane(&airport, plane2);

    Plane plane3;
    load_plane(&plane3, "CC789", "C");
    add_plane(&airport, plane3);

    handle_baggage(&airport);

    return 0;
}