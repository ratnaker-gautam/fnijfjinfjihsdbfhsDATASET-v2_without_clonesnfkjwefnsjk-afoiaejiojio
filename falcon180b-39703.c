//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    char destination[20];
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Flight %d", i + 1);
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: %s\n", bag.destination);
    printf("Carousel: %d\n", bag.carousel);
}

int main() {
    Bag bags[NUM_BAGS];
    int i;

    // Generate random bags
    generateBags(bags);

    // Print initial bag locations
    printf("Initial Bag Locations:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    // Simulate baggage handling process
    int numMoves = 0;
    while (numMoves < NUM_BAGS) {
        int fromCarousel = rand() % NUM_CAROUSELS;
        int toCarousel = rand() % NUM_CAROUSELS;

        int j;
        for (j = 0; j < NUM_BAGS; j++) {
            if (bags[j].carousel == fromCarousel) {
                bags[j].carousel = toCarousel;
                numMoves++;
                break;
            }
        }
    }

    // Print final bag locations
    printf("\nFinal Bag Locations:\n");
    for (i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    return 0;
}