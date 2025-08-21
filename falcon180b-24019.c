//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 10

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void generateBags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
    }
}

void displayCarousels() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: ", i + 1);
        for (int j = 0; j < BAG_SIZE; j++) {
            if (carousels[i] == -1 || carousels[i] == j) {
                printf("- ");
            } else {
                printf("%d ", carousels[i] + j * BAG_SIZE);
            }
        }
        printf("\n");
    }
}

void moveBags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == -1) {
            int carousel = rand() % NUM_CAROUSELS;
            while (carousels[carousel]!= -1) {
                carousel = rand() % NUM_CAROUSELS;
            }
            bags[i].carousel = carousel;
            carousels[carousel] = i + 1;
        } else if (carousels[bags[i].carousel]!= bags[i].id) {
            int newCarousel = rand() % NUM_CAROUSELS;
            while (carousels[newCarousel]!= -1 || carousels[newCarousel] == bags[i].id) {
                newCarousel = rand() % NUM_CAROUSELS;
            }
            bags[i].carousel = newCarousel;
            carousels[newCarousel] = bags[i].id;
        }
    }
}

int main() {
    generateBags();
    while (1) {
        system("clear");
        displayCarousels();
        moveBags();
        sleep(1);
    }
    return 0;
}