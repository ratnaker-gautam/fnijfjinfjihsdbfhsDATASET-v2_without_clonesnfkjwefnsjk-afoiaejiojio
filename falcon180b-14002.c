//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 8
#define NUM_DESTINATIONS 5

typedef struct {
    int id;
    int destination;
} Bag;

void generateBags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void sortBags(Bag bags[], int carousel) {
    int i, j;
    Bag temp;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[j].destination == carousel) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distributeBags(Bag bags[], int carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == carousel) {
            printf("Bag %d sent to carousel %d\n", bags[i].id, carousel);
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);

    int i;
    for (i = 0; i < NUM_CAROUSELS; i++) {
        sortBags(bags, i);
        distributeBags(bags, i);
    }

    return 0;
}