//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_PLANES 50

typedef struct {
    int flight_num;
    int dest;
    int plane_num;
} Flight;

typedef struct {
    int num;
    char dest;
} Baggage;

Flight flights[MAX_FLIGHTS];
Baggage bags[MAX_BAGS];

void init_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_num = i + 1;
        flights[i].dest = rand() % 26 + 'A';
        flights[i].plane_num = -1;
    }
}

void init_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].num = i + 1;
        bags[i].dest = rand() % 26 + 'A';
    }
}

void print_flight(Flight f) {
    printf("Flight %d to %c\n", f.flight_num, f.dest);
}

void print_bag(Baggage b) {
    printf("Bag %d to %c\n", b.num, b.dest);
}

int main() {
    srand(time(NULL));
    init_flights();
    init_bags();

    int num_bags = 0;
    while (num_bags < MAX_BAGS) {
        int f = rand() % MAX_FLIGHTS;
        if (flights[f].plane_num == -1) {
            flights[f].plane_num = num_bags + 1;
            num_bags++;
        }
    }

    int num_planes = 0;
    while (num_planes < MAX_PLANES) {
        int f = rand() % MAX_FLIGHTS;
        if (flights[f].plane_num == -1) {
            flights[f].plane_num = num_planes + 1;
            num_planes++;
        }
    }

    return 0;
}