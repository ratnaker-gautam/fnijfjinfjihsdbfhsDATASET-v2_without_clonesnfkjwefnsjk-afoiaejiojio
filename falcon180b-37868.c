//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DEST 10
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int destination;
    int carousel;
} Bag;

void generateBags(Bag bags[]);
void sortBags(Bag bags[]);
void printBags(Bag bags[]);
void distributeBags(Bag bags[]);

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags);
    printBags(bags);
    distributeBags(bags);
    return 0;
}

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DEST;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination == bags[j].destination &&
                bags[i].carousel == bags[j].carousel) {
                int temp = bags[i].destination;
                bags[i].destination = bags[j].destination;
                bags[j].destination = temp;
            }
        }
    }
}

void printBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Carousel %d\n", i + 1, bags[i].destination, bags[i].carousel);
    }
}

void distributeBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        int destination = bags[i].destination;
        int carousel = bags[i].carousel;
        printf("Distributing Bag %d to Carousel %d for Destination %d\n", i + 1, carousel, destination);
    }
}