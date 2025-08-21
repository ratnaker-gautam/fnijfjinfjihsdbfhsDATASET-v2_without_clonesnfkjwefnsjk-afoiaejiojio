//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
    }
}

void printBag(Bag bag) {
    printf("Bag %d destined for carousel %d\n", bag.id, bag.destination);
}

void moveBag(Bag bags[], int from, int to) {
    Bag temp = bags[from];
    bags[from] = bags[to];
    bags[to] = temp;
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);

    int numMoves = 0;
    while (numMoves < NUM_BAGS) {
        int start = rand() % NUM_BAGS;
        int end = rand() % NUM_BAGS;

        if (bags[start].carousel!= -1 && bags[start].carousel == bags[end].destination) {
            moveBag(bags, start, end);
            numMoves++;
        }
    }

    printf("All bags have reached their destinations.\n");

    return 0;
}