//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5
#define NUM_CHECKIN_COUNTERS 3
#define NUM_BAGGAGE_CLAIM_CAROUSELS 4

typedef struct {
    int id;
    int weight;
    int destination;
    int status; // 0 = checked in, 1 = on conveyor, 2 = at baggage claim carousel
} bag;

typedef struct {
    int id;
    int speed; // in bags per minute
    int capacity; // in bags
    int num_bags;
    bag *bags[NUM_BAGS];
} conveyor;

typedef struct {
    int id;
    int num_bags;
    bag *bags[NUM_BAGS];
} checkin_counter;

typedef struct {
    int id;
    int num_bags;
    bag *bags[NUM_BAGS];
} baggage_claim_carousel;

// function to generate a random bag
bag generate_bag()
{
    bag b;
    b.id = rand() % 1000000;
    b.weight = rand() % 50 + 1;
    b.destination = rand() % NUM_BAGGAGE_CLAIM_CAROUSELS;
    b.status = 0;
    return b;
}

// function to check in a bag
void check_in_bag(checkin_counter *counter, bag *b)
{
    counter->bags[counter->num_bags] = b;
    counter->num_bags++;
}

// function to move a bag from a checkin counter to a conveyor
void move_bag_to_conveyor(checkin_counter *counter, conveyor *conveyor)
{
    if (counter->num_bags > 0 && conveyor->num_bags < conveyor->capacity) {
        bag *b = counter->bags[counter->num_bags - 1];
        conveyor->bags[conveyor->num_bags] = b;
        conveyor->num_bags++;
        counter->num_bags--;
    }
}

// function to move a bag from a conveyor to a baggage claim carousel
void move_bag_to_carousel(conveyor *conveyor, baggage_claim_carousel *carousel)
{
    if (conveyor->num_bags > 0) {
        bag *b = conveyor->bags[conveyor->num_bags - 1];
        carousel->bags[carousel->num_bags] = b;
        carousel->num_bags++;
        conveyor->num_bags--;
    }
}

// function to print the status of the airport
void print_airport_status(checkin_counter *counters, conveyor *conveyors, baggage_claim_carousel *carousels)
{
    int i, j;

    printf("Checkin Counters:\n");
    for (i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        printf("Counter %d: %d bags\n", counters[i].id, counters[i].num_bags);
    }

    printf("\nConveyors:\n");
    for (i = 0; i < NUM_CONVEYORS; i++) {
        printf("Conveyor %d: %d bags\n", conveyors[i].id, conveyors[i].num_bags);
    }

    printf("\nBaggage Claim Carousels:\n");
    for (i = 0; i < NUM_BAGGAGE_CLAIM_CAROUSELS; i++) {
        printf("Carousel %d: %d bags\n", carousels[i].id, carousels[i].num_bags);
    }
}

int main()
{
    int i, j;

    // create the airport
    checkin_counter counters[NUM_CHECKIN_COUNTERS];
    for (i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        counters[i].id = i;
        counters[i].num_bags = 0;
    }

    conveyor conveyors[NUM_CONVEYORS];
    for (i = 0; i < NUM_CONVEYORS; i++) {
        conveyors[i].id = i;
        conveyors[i].speed = rand() % 10 + 1;
        conveyors[i].capacity = rand() % 50 + 1;
        conveyors[i].num_bags = 0;
    }

    baggage_claim_carousel carousels[NUM_BAGGAGE_CLAIM_CAROUSELS];
    for (i = 0; i < NUM_BAGGAGE_CLAIM_CAROUSELS; i++) {
        carousels[i].id = i;
        carousels[i].num_bags = 0;
    }

    // generate some bags
    bag bags[NUM_BAGS];
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i] = generate_bag();
    }

    // check in the bags
    for (i = 0; i < NUM_BAGS; i++) {
        check_in_bag(&counters[rand() % NUM_CHECKIN_COUNTERS], &bags[i]);
    }

    // move the bags from the checkin counters to the conveyors
    for (i = 0; i < NUM_CHECKIN_COUNTERS; i++) {
        for (j = 0; j < counters[i].num_bags; j++) {
            move_bag_to_conveyor(&counters[i], &conveyors[rand() % NUM_CONVEYORS]);
        }
    }

    // move the bags from the conveyors to the baggage claim carousels
    for (i = 0; i < NUM_CONVEYORS; i++) {
        for (j = 0; j < conveyors[i].num_bags; j++) {
            move_bag_to_carousel(&conveyors[i], &carousels[conveyors[i].bags[j]->destination]);
        }
    }

    // print the status of the airport
    print_airport_status(counters, conveyors, carousels);

    return 0;
}