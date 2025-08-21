//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_BAG_SIZE 100
#define MAX_BAG_WEIGHT 50
#define MAX_CONVEYOR_SPEED 10
#define BAG_DELIVERY_RATE 5
#define BAG_PICKUP_RATE 2

typedef struct {
    int id;
    int size;
    int weight;
    int destination;
} Bag;

void generateBag(Bag* bag) {
    bag->id = rand() % MAX_BAGS;
    bag->size = rand() % MAX_BAG_SIZE + 1;
    bag->weight = rand() % MAX_BAG_WEIGHT + 1;
    bag->destination = rand() % 3;
}

void printBag(Bag bag) {
    printf("Bag %d: Size %d, Weight %d, Destination %d\n", bag.id, bag.size, bag.weight, bag.destination);
}

void moveBag(Bag* bag, int direction) {
    if (direction == 1) {
        if (bag->destination == 1) {
            printf("Bag %d delivered to baggage claim.\n", bag->id);
        } else if (bag->destination == 2) {
            printf("Bag %d transferred to connecting flight.\n", bag->id);
        }
    } else {
        if (bag->destination == 2) {
            printf("Bag %d picked up from connecting flight.\n", bag->id);
        } else if (bag->destination == 1) {
            printf("Bag %d loaded onto departing flight.\n", bag->id);
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bag;
    int i;

    for (i = 0; i < 10; i++) {
        generateBag(&bag);
        printBag(bag);
    }

    return 0;
}