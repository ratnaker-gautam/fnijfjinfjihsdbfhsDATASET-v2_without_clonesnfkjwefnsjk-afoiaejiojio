//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

typedef struct {
    int id;
    char destination[20];
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "Carousel %d", rand() % NUM_CAROUSELS + 1);
        bags[i].carousel = rand() % NUM_CAROUSELS + 1;
    }
}

void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: Carousel %s\n", bag.destination);
}

void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = 0; j < NUM_BAGS - i - 1; j++) {
            if (bags[j].carousel > bags[j + 1].carousel) {
                Bag temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags);

    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }

    return 0;
}