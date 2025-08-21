//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_BAG_WEIGHT 50
#define CONVEYOR_SPEED 10
#define SORTING_SPEED 20
#define BAG_SIZE 10

typedef struct {
    int weight;
    int destination;
} Bag;

void generateBags(Bag bags[], int numBags) {
    srand(time(NULL));
    for (int i = 0; i < numBags; i++) {
        bags[i].weight = rand() % MAX_BAG_WEIGHT + 1;
        bags[i].destination = rand() % 10 + 1;
    }
}

void sortBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags - 1; i++) {
        for (int j = i + 1; j < numBags; j++) {
            if (bags[i].destination < bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void moveBags(Bag bags[], int numBags, int distance) {
    for (int i = 0; i < numBags; i++) {
        bags[i].destination -= distance;
    }
}

void printBags(Bag bags[], int numBags) {
    for (int i = 0; i < numBags; i++) {
        printf("Bag %d is %d kg and going to destination %d\n", i + 1, bags[i].weight, bags[i].destination);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags, NUM_BAGS);
    sortBags(bags, NUM_BAGS);

    int conveyorDistance = 0;
    int sortingDistance = 0;

    while (sortingDistance < CONVEYOR_SPEED) {
        moveBags(bags, NUM_BAGS, conveyorDistance);
        conveyorDistance += CONVEYOR_SPEED;
    }

    while (conveyorDistance < SORTING_SPEED) {
        moveBags(bags, NUM_BAGS, sortingDistance);
        sortingDistance += SORTING_SPEED;
    }

    printBags(bags, NUM_BAGS);

    return 0;
}