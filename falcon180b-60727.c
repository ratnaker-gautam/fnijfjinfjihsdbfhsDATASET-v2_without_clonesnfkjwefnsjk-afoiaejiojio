//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define NUM_PASSENGERS 100
#define NUM_HANDLERS 10

typedef struct {
    int id;
    char destination;
    int passenger_id;
    int handler_id;
    int status;
} Bag;

Bag bags[NUM_BAGS];

void initializeBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (i % NUM_DESTINATIONS);
        bags[i].passenger_id = i % NUM_PASSENGERS;
        bags[i].handler_id = i % NUM_HANDLERS;
        bags[i].status = 0;
    }
}

void printBag(Bag b) {
    printf("ID: %d\n", b.id);
    printf("Destination: %c\n", b.destination);
    printf("Passenger ID: %d\n", b.passenger_id);
    printf("Handler ID: %d\n", b.handler_id);
    printf("Status: %d\n", b.status);
}

int main() {
    srand(time(NULL));
    initializeBags();

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d:\n", i + 1);
        printBag(bags[i]);
    }

    return 0;
}