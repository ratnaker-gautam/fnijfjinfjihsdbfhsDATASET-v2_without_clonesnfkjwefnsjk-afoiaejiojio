//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define NUM_BAGS_PER_CAROUSEL (NUM_BAGS / NUM_CAROUSELS)
#define MAX_BAG_SIZE 50
#define MIN_BAG_SIZE 10

typedef struct {
    int size;
    char destination;
} Bag;

void generateBags(Bag bags[]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].size = rand() % (MAX_BAG_SIZE - MIN_BAG_SIZE + 1) + MIN_BAG_SIZE;
        bags[i].destination = rand() % 26 + 'A';
    }
}

void printBag(Bag bag) {
    printf("Bag size: %d, Destination: %c\n", bag.size, bag.destination);
}

void sortBagsBySize(Bag bags[]) {
    int i, j;
    Bag temp;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].size > bags[j].size) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags(Bag bags[], char carousels[]) {
    int i, j, k;
    for (i = 0; i < NUM_BAGS; i++) {
        for (j = 0; j < NUM_CAROUSELS; j++) {
            if (carousels[j] == bags[i].destination) {
                k = (i / NUM_BAGS_PER_CAROUSEL) * NUM_BAGS_PER_CAROUSEL + j * NUM_BAGS_PER_CAROUSEL;
                while (k < i) {
                    printf("Bag %c%d placed on carousel %c\n", bags[k].destination, bags[k].size, carousels[j]);
                    k++;
                }
                printf("Bag %c%d placed on carousel %c\n", bags[i].destination, bags[i].size, carousels[j]);
                break;
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    char carousels[NUM_CAROUSELS];
    generateBags(bags);
    sortBagsBySize(bags);
    printf("Sorted bags by size:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printBag(bags[i]);
    }
    distributeBags(bags, carousels);
    return 0;
}