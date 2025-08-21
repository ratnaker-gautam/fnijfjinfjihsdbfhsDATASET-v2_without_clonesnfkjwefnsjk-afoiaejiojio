//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define TIME_PER_BAG 2

// struct for baggage
typedef struct {
    int id;
    char destination[10];
} Bag;

// struct for baggage carousel
typedef struct {
    Bag bags[NUM_BAGS];
    int numBags;
    int currentBag;
} Carousel;

// function prototypes
void initBags(Bag bags[], int numBags);
void initCarousel(Carousel *carousel);
void addBag(Carousel *carousel, Bag bag);
void removeBag(Carousel *carousel);
void printCarousel(Carousel carousel);

int main() {
    Bag bags[NUM_BAGS];
    initBags(bags, NUM_BAGS);

    Carousel carousel;
    initCarousel(&carousel);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        addBag(&carousel, bags[i]);
    }

    int numBagsProcessed = 0;
    while (numBagsProcessed < NUM_BAGS) {
        removeBag(&carousel);
        numBagsProcessed++;
        printCarousel(carousel);
        sleep(TIME_PER_BAG);
    }

    return 0;
}

void initBags(Bag bags[], int numBags) {
    srand(time(NULL));

    int i;
    for (i = 0; i < numBags; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Destination %d", rand() % NUM_DESTINATIONS + 1);
    }
}

void initCarousel(Carousel *carousel) {
    carousel->numBags = 0;
    carousel->currentBag = 0;
}

void addBag(Carousel *carousel, Bag bag) {
    carousel->bags[carousel->numBags] = bag;
    carousel->numBags++;
}

void removeBag(Carousel *carousel) {
    if (carousel->numBags == 0) {
        return;
    }

    Bag bag = carousel->bags[carousel->currentBag];
    carousel->numBags--;

    if (carousel->currentBag == carousel->numBags) {
        carousel->currentBag = 0;
    } else {
        carousel->currentBag++;
    }

    printf("Bag %d with destination %s has been removed from the carousel.\n", bag.id, bag.destination);
}

void printCarousel(Carousel carousel) {
    int i;
    for (i = 0; i < carousel.numBags; i++) {
        Bag bag = carousel.bags[i];
        printf("Bag %d with destination %s is currently on the carousel.\n", bag.id, bag.destination);
    }
}