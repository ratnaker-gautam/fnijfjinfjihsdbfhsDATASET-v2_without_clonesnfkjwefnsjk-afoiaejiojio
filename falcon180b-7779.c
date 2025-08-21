//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5

typedef struct {
    int id;
    char destination[50];
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Destination %d", rand() % 10 + 1);
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: %s\n", bag.destination);
    printf("Carousel: %d\n\n", bag.carousel);
}

void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].carousel > bags[j].carousel) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    printf("Unsorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    sortBags(bags);
    printf("Sorted bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    return 0;
}