//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CARTS 10
#define NUM_FLIGHTS 5
#define NUM_DESTINATIONS 10

typedef struct {
    int flight_number;
    char origin[20];
    char destination[20];
    int num_bags;
} Flight;

typedef struct {
    int cart_number;
    int capacity;
    int num_bags;
} Cart;

void generate_flights(Flight flights[]) {
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        sprintf(flights[i].origin, "City %d", i + 1);
        sprintf(flights[i].destination, "City %d", rand() % NUM_DESTINATIONS + 1);
        flights[i].num_bags = rand() % 50 + 1;
    }
}

void generate_carts(Cart carts[]) {
    for (int i = 0; i < NUM_CARTS; i++) {
        carts[i].cart_number = i + 1;
        carts[i].capacity = rand() % 100 + 1;
        carts[i].num_bags = 0;
    }
}

int compare_flights(const void *a, const void *b) {
    Flight *flight1 = (Flight *) a;
    Flight *flight2 = (Flight *) b;

    if (flight1->destination[0] == 'A' || flight1->destination[0] == 'a')
        return -1;
    else if (flight2->destination[0] == 'A' || flight2->destination[0] == 'a')
        return 1;
    else
        return 0;
}

int main() {
    srand(time(NULL));

    Flight flights[NUM_FLIGHTS];
    generate_flights(flights);

    Cart carts[NUM_CARTS];
    generate_carts(carts);

    qsort(flights, NUM_FLIGHTS, sizeof(Flight), compare_flights);

    for (int i = 0; i < NUM_FLIGHTS; i++) {
        printf("Flight %d: %s -> %s (%d bags)\n", flights[i].flight_number, flights[i].origin, flights[i].destination, flights[i].num_bags);
    }

    return 0;
}