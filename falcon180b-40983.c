//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define MAX_BAGS_PER_CAROUSEL 25

// Struct to represent a baggage
typedef struct {
    int id;
    int destination;
    int carousel;
} Baggage;

// Struct to represent a carousel
typedef struct {
    int id;
    int numBags;
    Baggage bags[MAX_BAGS_PER_CAROUSEL];
} Carousel;

// Function prototypes
void generateRandomBaggage(Baggage* baggage, int numBags);
void sortBaggageByDestination(Baggage* baggage, int numBags);
int compareBaggage(const void* a, const void* b);
void printBaggage(Baggage* baggage, int numBags);
void distributeBaggageToCarousels(Baggage* baggage, Carousel* carousels, int numCarousels);
void simulateBaggageHandling(int numBags, int numCarousels);

int main() {
    srand(time(NULL));

    Baggage baggage[NUM_BAGS];
    Carousel carousels[NUM_CAROUSELS];

    generateRandomBaggage(baggage, NUM_BAGS);
    sortBaggageByDestination(baggage, NUM_BAGS);

    simulateBaggageHandling(NUM_BAGS, NUM_CAROUSELS);

    return 0;
}

void generateRandomBaggage(Baggage* baggage, int numBags) {
    for (int i = 0; i < numBags; i++) {
        baggage[i].id = i + 1;
        baggage[i].destination = rand() % NUM_CAROUSELS + 1;
    }
}

void sortBaggageByDestination(Baggage* baggage, int numBags) {
    qsort(baggage, numBags, sizeof(Baggage), compareBaggage);
}

int compareBaggage(const void* a, const void* b) {
    Baggage* baggageA = (Baggage*)a;
    Baggage* baggageB = (Baggage*)b;

    if (baggageA->destination < baggageB->destination) {
        return -1;
    } else if (baggageA->destination > baggageB->destination) {
        return 1;
    } else {
        return 0;
    }
}

void printBaggage(Baggage* baggage, int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Baggage %d is destined for carousel %d\n", baggage[i].id, baggage[i].destination);
    }
}

void distributeBaggageToCarousels(Baggage* baggage, Carousel* carousels, int numCarousels) {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carouselId = baggage[i].destination - 1;
        if (carousels[carouselId].numBags < MAX_BAGS_PER_CAROUSEL) {
            carousels[carouselId].bags[carousels[carouselId].numBags++] = baggage[i];
        } else {
            printf("Carousel %d is full. Baggage %d will be delayed.\n", carouselId + 1, baggage[i].id);
        }
    }
}

void simulateBaggageHandling(int numBags, int numCarousels) {
    Baggage baggage[NUM_BAGS];
    Carousel carousels[NUM_CAROUSELS];

    generateRandomBaggage(baggage, numBags);
    sortBaggageByDestination(baggage, numBags);

    distributeBaggageToCarousels(baggage, carousels, numCarousels);

    for (int i = 0; i < numCarousels; i++) {
        printf("Carousel %d has the following baggage:\n", i + 1);
        printBaggage(carousels[i].bags, carousels[i].numBags);
    }
}