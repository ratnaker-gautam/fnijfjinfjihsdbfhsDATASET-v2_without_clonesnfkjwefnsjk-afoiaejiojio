//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define NUM_CAROUSELS 5

typedef struct {
    int carousel;
    int destination;
} Bag;

void initializeBags(Bag bags[], int numBags) {
    int i;
    for (i = 0; i < numBags; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].destination = rand() % NUM_CAROUSELS;
    }
}

void printBag(const Bag *bag) {
    printf("Bag %d: Carousel %d -> Destination %d\n", bag->carousel, bag->destination);
}

int main() {
    srand(time(NULL));

    Bag bags[MAX_BAGS];
    int numBags = rand() % MAX_BAGS + 1;

    initializeBags(bags, numBags);

    int numSwaps = 0;
    int numMoves = 0;

    while (numSwaps < numBags) {
        int i;
        for (i = 0; i < numBags; i++) {
            if (bags[i].carousel!= bags[i].destination) {
                int j;
                for (j = 0; j < numBags; j++) {
                    if (bags[j].carousel == bags[i].destination && bags[j].destination == bags[i].carousel) {
                        Bag temp = bags[i];
                        bags[i] = bags[j];
                        bags[j] = temp;
                        numSwaps++;
                        break;
                    }
                }
            }
        }

        for (i = 0; i < numBags; i++) {
            if (bags[i].carousel!= bags[i].destination) {
                bags[i].carousel = (bags[i].carousel + 1) % NUM_CAROUSELS;
                numMoves++;
            }
        }
    }

    printf("Number of bag swaps: %d\n", numSwaps);
    printf("Number of bag moves: %d\n", numMoves);

    return 0;
}