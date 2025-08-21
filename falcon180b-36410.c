//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 50
#define NUM_DESTINATIONS 5
#define NUM_CAROUSELS 3
#define BAG_SIZE 1
#define BAG_WEIGHT 10
#define BAG_VALUE 1000
#define BAG_DELAY_MIN 1
#define BAG_DELAY_MAX 5

// Bag structure
typedef struct {
    int id;
    int destination;
    int carousel;
    int size;
    int weight;
    int value;
    int delay;
} Bag;

// Function prototypes
void generateBags(Bag bags[]);
int getRandom(int min, int max);
void printBag(Bag bag);
void sortBags(Bag bags[], int size, int (*compare)(const void *, const void *));

// Function to generate random bags
void generateBags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = getRandom(1, NUM_DESTINATIONS);
        bags[i].carousel = getRandom(1, NUM_CAROUSELS);
        bags[i].size = BAG_SIZE;
        bags[i].weight = BAG_WEIGHT;
        bags[i].value = BAG_VALUE;
        bags[i].delay = getRandom(BAG_DELAY_MIN, BAG_DELAY_MAX);
    }
}

// Function to get a random number between min and max
int getRandom(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to print a bag
void printBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: %d\n", bag.destination);
    printf("Carousel: %d\n", bag.carousel);
    printf("Size: %d\n", bag.size);
    printf("Weight: %d\n", bag.weight);
    printf("Value: $%d\n", bag.value);
    printf("Delay: %d seconds\n", bag.delay);
}

// Function to sort bags by destination
void sortBags(Bag bags[], int size, int (*compare)(const void *, const void *)) {
    qsort(bags, size, sizeof(Bag), compare);
}

// Function to compare bags by destination
int compareDestinations(const void *a, const void *b) {
    Bag bagA = *((Bag *) a);
    Bag bagB = *((Bag *) b);
    return bagA.destination - bagB.destination;
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    printf("Unsorted bags:\n");
    sortBags(bags, NUM_BAGS, compareDestinations);
    printf("Sorted by destination:\n");
    return 0;
}