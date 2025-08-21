//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 20
#define NUM_AIRLINES 10
#define NUM_DESTINATIONS 50
#define BAG_SIZE 50

typedef struct {
    int airline;
    int destination;
    int carousel;
    int time;
} Bag;

void generateBags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].airline = rand() % NUM_AIRLINES;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].time = rand() % 1000;
    }
}

void sortBags(Bag bags[]) {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].time > bags[j].time) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void printBags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Airline: %d, Destination: %d, Carousel: %d, Time: %d\n", bags[i].airline, bags[i].destination, bags[i].carousel, bags[i].time);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    srand(time(NULL));
    generateBags(bags);
    sortBags(bags);
    printBags(bags);
    return 0;
}