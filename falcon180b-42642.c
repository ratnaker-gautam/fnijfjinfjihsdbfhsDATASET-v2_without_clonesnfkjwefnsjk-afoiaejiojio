//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define NUM_BAGGAGE_CLAIMS 5
#define MAX_NUM_PASSENGERS 200

struct Bag {
    char *destination;
    int flight_number;
    int carousel_number;
};

struct BaggageClaim {
    int num_passengers;
    int num_bags;
    struct Bag bags[NUM_BAGS];
};

void generate_bags(struct Bag bags[], int num_bags) {
    srand(time(NULL));
    for (int i = 0; i < num_bags; i++) {
        bags[i].destination = (char *)malloc(20 * sizeof(char));
        sprintf(bags[i].destination, "Destination %d", i + 1);
        bags[i].flight_number = rand() % 1000 + 1;
        bags[i].carousel_number = rand() % NUM_CAROUSELS + 1;
    }
}

void print_bags(struct Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: Destination %s, Flight number %d, Carousel number %d\n", i + 1, bags[i].destination, bags[i].flight_number, bags[i].carousel_number);
    }
}

void claim_bags(struct BaggageClaim *claim, struct Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        if (claim->num_passengers < MAX_NUM_PASSENGERS) {
            claim->num_passengers++;
            claim->num_bags++;
            claim->bags[i] = bags[i];
        } else {
            printf("Sorry, no more space in baggage claim area.\n");
        }
    }
}

void main() {
    struct Bag bags[NUM_BAGS];
    generate_bags(bags, NUM_BAGS);
    print_bags(bags, NUM_BAGS);

    struct BaggageClaim claim;
    claim.num_passengers = 0;
    claim.num_bags = 0;

    for (int i = 0; i < NUM_BAGS; i++) {
        claim_bags(&claim, bags, NUM_BAGS);
    }

    printf("Number of passengers: %d\n", claim.num_passengers);
    printf("Number of bags claimed: %d\n", claim.num_bags);
}