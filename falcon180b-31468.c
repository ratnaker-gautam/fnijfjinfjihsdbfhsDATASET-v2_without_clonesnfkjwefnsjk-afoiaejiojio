//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 3
#define BAG_WEIGHT_LIMIT 20
#define CAROUSEL_CAPACITY 30

typedef struct {
    int id;
    char destination[20];
    int weight;
} Bag;

Bag bags[NUM_BAGS];
int numBags = 0;

void generateBags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Destination %d", rand() % 10 + 1);
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
        numBags++;
    }
}

void printBag(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Destination: %s\n", bag.destination);
    printf("Weight: %d kg\n\n", bag.weight);
}

void sortBagsByWeight() {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags() {
    int bagsPerCarousel = numBags / NUM_CAROUSELS;
    int remainder = numBags % NUM_CAROUSELS;

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        int startIndex = i * bagsPerCarousel;
        int endIndex = startIndex + bagsPerCarousel - 1;

        if (i < remainder) {
            endIndex++;
        }

        for (int j = startIndex; j <= endIndex; j++) {
            printf("Bag %d placed on Carousel %d\n", bags[j].id, i + 1);
        }
    }
}

int main() {
    generateBags();
    sortBagsByWeight();
    distributeBags();

    return 0;
}