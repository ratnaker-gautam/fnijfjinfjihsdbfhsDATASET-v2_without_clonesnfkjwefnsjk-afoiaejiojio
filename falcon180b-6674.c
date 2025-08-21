//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAGS_PER_FLIGHT 20
#define FLIGHTS_PER_HOUR 6
#define MINUTES_PER_HOUR 60

typedef struct {
    int flight_number;
    int carousel_number;
    int time_to_claim;
} Bag;

void initialize_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].flight_number = i % FLIGHTS_PER_HOUR + 1;
        bags[i].carousel_number = i % NUM_CAROUSELS;
        bags[i].time_to_claim = rand() % (15 * MINUTES_PER_HOUR) + 1;
    }
}

void print_bag_info(Bag bag) {
    printf("Flight %d, Carousel %d, Time to Claim: %d minutes\n",
           bag.flight_number, bag.carousel_number, bag.time_to_claim);
}

void simulate_baggage_handling(Bag bags[], int num_bags) {
    srand(time(NULL));
    initialize_bags(bags, num_bags);

    printf("Simulating baggage handling for %d flights...\n", FLIGHTS_PER_HOUR);

    for (int i = 0; i < FLIGHTS_PER_HOUR; i++) {
        printf("Flight %d has arrived.\n", i + 1);

        for (int j = 0; j < BAGS_PER_FLIGHT; j++) {
            Bag bag = bags[(i * BAGS_PER_FLIGHT + j) % num_bags];
            print_bag_info(bag);
        }

        printf("\n");
    }
}

int main() {
    Bag bags[NUM_BAGS];
    simulate_baggage_handling(bags, NUM_BAGS);

    return 0;
}