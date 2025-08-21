//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int carousel;
    int position;
} Bag;

Bag bags[NUM_BAGS];

void initializeBags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }
}

void printBags() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is on carousel %d at position %d\n", i + 1, bags[i].carousel, bags[i].position);
    }
}

void moveBags(int numMoves) {
    int i;
    for (i = 0; i < numMoves; i++) {
        int bagIndex = rand() % NUM_BAGS;
        int carousel = bags[bagIndex].carousel;
        int position = bags[bagIndex].position;
        if (position == 0) {
            position = BAG_SIZE - 1;
        } else {
            position--;
        }
        bags[bagIndex].position = position;
        printf("Bag %d moved from position %d to %d on carousel %d\n", bagIndex + 1, position, bags[bagIndex].position, carousel);
    }
}

int main() {
    initializeBags();
    int numMoves;
    printf("Enter the number of moves: ");
    scanf("%d", &numMoves);
    moveBags(numMoves);
    printBags();
    return 0;
}