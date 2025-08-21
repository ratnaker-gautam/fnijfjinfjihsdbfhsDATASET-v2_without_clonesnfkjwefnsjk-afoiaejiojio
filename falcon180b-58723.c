//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    char destination[20];
    int carousel;
} Bag;

void generateBags(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].id = rand() % MAX_BAGS;
        sprintf(bags[i].destination, "Carousel %d", rand() % NUM_CAROUSELS + 1);
        bags[i].carousel = rand() % NUM_CAROUSELS + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: Carousel %s\n", bag.destination);
    printf("Carousel: %d\n", bag.carousel);
    printf("\n");
}

void sortBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].carousel > bags[j].carousel) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    Bag bags[MAX_BAGS];
    int numBags = rand() % MAX_BAGS + 1;

    generateBags(bags, numBags);
    printf("Unsorted Bags:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    sortBags(bags, numBags);
    printf("\nSorted Bags:\n");
    for (int i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    return 0;
}