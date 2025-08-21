//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 5
#define MAX_BAGS_PER_CAROUSEL 200
#define BAG_SIZE_THRESHOLD 50

typedef struct {
    int id;
    int size; // in kg
} Bag;

void generateBags(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].id = i + 1;
        bags[i].size = rand() % 101; // generate random size between 0 and 100 kg
    }
}

void printBag(const Bag *bag) {
    printf("Bag %d: %.2f kg\n", bag->id, bag->size / 100.0);
}

void sortBagsBySize(Bag bags[], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[j].size < bags[i].size) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags(Bag bags[], int numBags, int numCarousels) {
    int bagsPerCarousel = numBags / numCarousels;
    int remainingBags = numBags % numCarousels;

    for (int i = 0; i < numCarousels; i++) {
        int startIndex = i * bagsPerCarousel;
        int endIndex = (i == numCarousels - 1)? numBags - 1 : (i + 1) * bagsPerCarousel - 1;

        for (int j = startIndex; j <= endIndex; j++) {
            if (bags[j].size <= BAG_SIZE_THRESHOLD) {
                printf("Bag %d assigned to carousel %d\n", bags[j].id, i + 1);
                break;
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);
    sortBagsBySize(bags, NUM_BAGS);
    distributeBags(bags, NUM_BAGS, NUM_CAROUSELS);

    return 0;
}