//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGGAGES 100
#define NUM_PLANES 10
#define NUM_CAROUSELS 5
#define MAX_WAIT_TIME 300 // seconds

typedef struct baggage {
    int id;
    int destination;
    int carousel;
    int wait_time;
} Baggage;

void generate_baggage(Baggage* baggage) {
    srand(time(NULL));
    baggage->id = rand() % NUM_BAGGAGES;
    baggage->destination = rand() % NUM_PLANES;
    baggage->carousel = rand() % NUM_CAROUSELS;
    baggage->wait_time = rand() % MAX_WAIT_TIME;
}

void print_baggage(Baggage baggage) {
    printf("Baggage %d is destined for plane %d and will be placed on carousel %d. Its wait time is %d seconds.\n",
           baggage.id, baggage.destination, baggage.carousel, baggage.wait_time);
}

void place_baggage_on_carousel(Baggage* baggage, int carousel_num) {
    baggage->carousel = carousel_num;
    printf("Baggage %d has been placed on carousel %d.\n", baggage->id, baggage->carousel);
}

void remove_baggage_from_carousel(Baggage* baggage) {
    printf("Baggage %d has been removed from carousel %d.\n", baggage->id, baggage->carousel);
}

int main() {
    Baggage baggage[NUM_BAGGAGES];
    int i;

    // Generate random baggage
    for (i = 0; i < NUM_BAGGAGES; i++) {
        generate_baggage(&baggage[i]);
        print_baggage(baggage[i]);
    }

    // Place baggage on carousels
    for (i = 0; i < NUM_BAGGAGES; i++) {
        place_baggage_on_carousel(&baggage[i], rand() % NUM_CAROUSELS);
    }

    // Remove baggage from carousels
    for (i = 0; i < NUM_BAGGAGES; i++) {
        remove_baggage_from_carousel(&baggage[i]);
    }

    return 0;
}