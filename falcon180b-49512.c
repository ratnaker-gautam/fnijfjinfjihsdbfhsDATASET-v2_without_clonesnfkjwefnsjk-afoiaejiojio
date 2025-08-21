//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_WEIGHT_LIMIT 50
#define CAROUSEL_CAPACITY 20

typedef struct {
    int weight;
    char destination[20];
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for(int i=0; i<NUM_BAGS; i++) {
        bags[i].weight = rand() % 101;
        sprintf(bags[i].destination, "Destination %d", i+1);
    }
}

void sortBags(Bag bags[]) {
    for(int i=0; i<NUM_BAGS-1; i++) {
        for(int j=i+1; j<NUM_BAGS; j++) {
            if(bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void displayBags(Bag bags[]) {
    for(int i=0; i<NUM_BAGS; i++) {
        printf("Bag %d weighs %d kg and is destined for %s\n", i+1, bags[i].weight, bags[i].destination);
    }
}

void distributeBags(Bag bags[], int carousels[]) {
    int currentCarousel = 0;
    int bagsDistributed = 0;

    while(bagsDistributed < NUM_BAGS) {
        if(carousels[currentCarousel] < CAROUSEL_CAPACITY) {
            carousels[currentCarousel]++;
            bagsDistributed++;
        } else {
            currentCarousel = (currentCarousel + 1) % NUM_CAROUSELS;
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    int carousels[NUM_CAROUSELS] = {0};

    generateBags(bags);
    sortBags(bags);
    displayBags(bags);

    distributeBags(bags, carousels);

    printf("\n");
    for(int i=0; i<NUM_CAROUSELS; i++) {
        printf("Carousel %d has %d bags\n", i+1, carousels[i]);
    }

    return 0;
}