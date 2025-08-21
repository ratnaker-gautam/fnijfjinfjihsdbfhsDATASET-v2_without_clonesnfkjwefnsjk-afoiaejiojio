//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 5
#define BAG_SIZE 10

struct Bag {
    int id;
    int destinationCarousel;
    int currentCarousel;
    int timeLeft;
    int size;
};

void initBags(struct Bag bags[]) {
    int i;
    srand(time(0));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destinationCarousel = rand() % NUM_CAROUSELS + 1;
        bags[i].currentCarousel = 0;
        bags[i].timeLeft = rand() % 10 + 1;
        bags[i].size = rand() % BAG_SIZE + 1;
    }
}

void printBag(struct Bag bag) {
    printf("Bag %d, Destination: %d, Current Carousel: %d, Time Left: %d, Size: %d\n",
           bag.id, bag.destinationCarousel, bag.currentCarousel, bag.timeLeft, bag.size);
}

void moveBags(struct Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].timeLeft > 0) {
            bags[i].timeLeft--;
        } else if (bags[i].currentCarousel!= bags[i].destinationCarousel) {
            int j;
            for (j = 0; j < NUM_CAROUSELS; j++) {
                if (j == bags[i].destinationCarousel && bags[i].size <= BAG_SIZE) {
                    bags[i].currentCarousel = j;
                    break;
                }
            }
        }
    }
}

int main() {
    struct Bag bags[NUM_BAGS];
    initBags(bags);

    int i;
    for (i = 0; i < 100; i++) {
        moveBags(bags);
        printf("Round %d:\n", i + 1);
        for (int j = 0; j < NUM_CAROUSELS; j++) {
            printf("Carousel %d:\n", j + 1);
            int count = 0;
            while (count < NUM_BAGS && bags[count].currentCarousel == j) {
                printBag(bags[count]);
                count++;
            }
        }
        printf("\n");
    }

    return 0;
}