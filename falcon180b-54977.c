//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define CAROUSEL_CAPACITY 30

typedef struct {
    int id;
    char destination[20];
} Bag;

void generateBags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Destination %d", i + 1);
    }
}

void printBag(const Bag bag) {
    printf("Bag %d: Destination %s\n", bag.id, bag.destination);
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    generateBags(bags);

    int carouselIndex = 0;
    int numBagsOnCarousel = 0;
    int numBagsOffloaded = 0;

    while (numBagsOffloaded < NUM_BAGS) {
        if (numBagsOnCarousel == 0) {
            // Load bags onto carousel
            int numBagsToLoad = rand() % 5 + 1;
            for (int i = 0; i < numBagsToLoad; i++) {
                int bagIndex = rand() % NUM_BAGS;
                while (bags[bagIndex].id == numBagsOffloaded) {
                    bagIndex = rand() % NUM_BAGS;
                }
                bags[bagIndex].id = numBagsOffloaded;
                numBagsOffloaded++;
            }
            numBagsOnCarousel = numBagsToLoad;
        } else {
            // Unload bags from carousel
            int numBagsToUnload = rand() % numBagsOnCarousel + 1;
            for (int i = 0; i < numBagsToUnload; i++) {
                printBag(bags[carouselIndex]);
                carouselIndex = (carouselIndex + 1) % NUM_CAROUSELS;
                numBagsOnCarousel--;
            }
        }
    }

    return 0;
}