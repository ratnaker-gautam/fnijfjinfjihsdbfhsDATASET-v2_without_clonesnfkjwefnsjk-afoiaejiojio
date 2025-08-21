//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_HANDLERS 5

typedef struct {
    int id;
    char origin;
    char destination;
    int handler;
} Bag;

Bag bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J'};

void shuffle(Bag *bags, int n) {
    int i, j;
    for (i = 0; i < n; i++) {
        j = rand() % n;
        Bag temp = bags[i];
        bags[i] = bags[j];
        bags[j] = temp;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Origin %c, Destination %c, Handler %d\n", bag.id, bag.origin, bag.destination, bag.handler);
}

void distribute_bags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].origin = 'A';
        bags[i].destination = destinations[rand() % NUM_DESTINATIONS];
        bags[i].handler = rand() % NUM_HANDLERS + 1;
    }
}

int main() {
    srand(time(NULL));
    distribute_bags();
    printf("Initial bag distribution:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }
    return 0;
}