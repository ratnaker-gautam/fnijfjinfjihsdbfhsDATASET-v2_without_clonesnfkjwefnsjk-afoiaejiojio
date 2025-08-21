//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50

typedef struct {
    int id;
    char destination[50];
    int carousel;
} Bag;

Bag bags[MAX_BAGS];
int numBags = 0;

void generateRandomBag() {
    srand(time(0));
    int id = rand() % MAX_BAGS;
    while (id < numBags) {
        id = rand() % MAX_BAGS;
    }
    bags[id].id = id;
    strcpy(bags[id].destination, "Random Destination");
    bags[id].carousel = rand() % NUM_CAROUSELS;
    numBags++;
}

void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: %s\n", bag.destination);
    printf("Carousel: %d\n", bag.carousel);
}

void sortBagsByCarousel(int carousel) {
    int i, j;
    Bag temp;

    for (i = 0; i < numBags - 1; i++) {
        for (j = 0; j < numBags - i - 1; j++) {
            if (bags[j].carousel > carousel) {
                temp = bags[j];
                bags[j] = bags[j+1];
                bags[j+1] = temp;
            }
        }
    }
}

int main() {
    int i;

    for (i = 0; i < MAX_BAGS; i++) {
        generateRandomBag();
    }

    printf("Unsorted Bags:\n");
    for (i = 0; i < numBags; i++) {
        printBag(bags[i]);
    }

    sortBagsByCarousel(1);

    printf("\nBags on Carousel 1:\n");
    for (i = 0; i < numBags; i++) {
        if (bags[i].carousel == 1) {
            printBag(bags[i]);
        }
    }

    return 0;
}