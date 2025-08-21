//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    char color[10];
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 2;
        sprintf(bags[i].color, "Bag %d", i + 1);
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

void displayBag(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Destination: %d\n", bag.destination);
    printf("Color: %s\n", bag.color);
    printf("Carousel: %d\n\n", bag.carousel);
}

void sortBags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination == bags[j].destination) {
                if (bags[i].carousel > bags[j].carousel) {
                    Bag temp = bags[i];
                    bags[i] = bags[j];
                    bags[j] = temp;
                }
            } else if (bags[i].destination > bags[j].destination) {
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
    sortBags(bags);

    printf("Sorted Bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        displayBag(bags[i]);
    }

    return 0;
}