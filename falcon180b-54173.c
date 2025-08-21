//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define NUM_PASSENGERS 20

typedef struct {
    int carousel;
    int destination;
    int passenger;
    char *color;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].passenger = rand() % NUM_PASSENGERS + 1;
        bags[i].color = malloc(10 * sizeof(char));
        sprintf(bags[i].color, "Bag %d", i + 1);
    }
    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = -1;
    }
}

void print_bag(Bag b) {
    printf("Carousel: %d\n", b.carousel);
    printf("Destination: %d\n", b.destination);
    printf("Passenger: %d\n", b.passenger);
    printf("Color: %s\n", b.color);
}

int main() {
    srand(time(NULL));
    init();

    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}