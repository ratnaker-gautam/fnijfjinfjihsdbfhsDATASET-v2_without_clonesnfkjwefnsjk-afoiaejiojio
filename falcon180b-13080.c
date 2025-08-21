//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define NUM_HANDLERS 20

typedef struct {
    int id;
    char destination;
} Bag;

typedef struct {
    char name[20];
    int speed;
} Handler;

Bag bags[NUM_BAGS];
Handler handlers[NUM_HANDLERS];

void generateBags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (rand() % NUM_DESTINATIONS);
    }
}

void generateHandlers() {
    int i;
    for (i = 0; i < NUM_HANDLERS; i++) {
        handlers[i].name[0] = 'H' + i;
        handlers[i].speed = rand() % 100;
    }
}

void displayBag(Bag bag) {
    printf("Bag %d is destined for %c\n", bag.id, bag.destination);
}

void displayHandler(Handler handler) {
    printf("Handler %s has a speed of %d\n", handler.name, handler.speed);
}

int main() {
    int i, j;
    generateBags();
    generateHandlers();
    printf("Baggage Handling Simulation\n");
    for (i = 0; i < NUM_BAGS; i++) {
        displayBag(bags[i]);
    }
    for (i = 0; i < NUM_HANDLERS; i++) {
        displayHandler(handlers[i]);
    }
    return 0;
}