//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 50
#define BELT_CAPACITY 5

typedef struct {
    int id;
    int weight;
    char owner[50];
} Bag;

typedef struct {
    Bag bags[BELT_CAPACITY];
    int front;
    int rear;
    int count;
} ConveyorBelt;

void initBelt(ConveyorBelt* belt) {
    belt->front = 0;
    belt->rear = -1;
    belt->count = 0;
}

int isFull(ConveyorBelt* belt) {
    return belt->count == BELT_CAPACITY;
}

int isEmpty(ConveyorBelt* belt) {
    return belt->count == 0;
}

void addBag(ConveyorBelt* belt, Bag bag) {
    if (!isFull(belt)) {
        belt->rear = (belt->rear + 1) % BELT_CAPACITY;
        belt->bags[belt->rear] = bag;
        belt->count++;
        printf("Bag ID %d added to the conveyor belt. Owner: %s\n", bag.id, bag.owner);
    } else {
        printf("Conveyor belt is full! Cannot add Bag ID %d.\n", bag.id);
    }
}

Bag removeBag(ConveyorBelt* belt) {
    Bag emptyBag = {0, 0, ""};
    if (!isEmpty(belt)) {
        Bag removedBag = belt->bags[belt->front];
        belt->front = (belt->front + 1) % BELT_CAPACITY;
        belt->count--;
        printf("Bag ID %d removed from the conveyor belt. Owner: %s\n", removedBag.id, removedBag.owner);
        return removedBag;
    } else {
        printf("Conveyor belt is empty! No bags to remove.\n");
        return emptyBag;
    }
}

void simulateBaggageHandling() {
    srand(time(NULL));
    ConveyorBelt belt;
    initBelt(&belt);
    Bag bags[MAX_BAGS];

    // Generate random bags
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % 21 + 1; // Weight between 1 to 21 kg
        snprintf(bags[i].owner, sizeof(bags[i].owner), "Owner%d", rand() % 100);
    }

    int totalBagsHandled = 0;
    while (totalBagsHandled < MAX_BAGS) {
        if (!isFull(&belt)) {
            int randIndex = rand() % MAX_BAGS;
            addBag(&belt, bags[randIndex]);
            totalBagsHandled++;
        }
        sleep(1); // Simulates time taken to load bags onto the belt

        if (!isEmpty(&belt)) {
            removeBag(&belt);
        }
        sleep(2); // Simulates time taken for a bag to reach the airplane
    }

    // Final removal of remaining bags in the conveyor belt
    while (!isEmpty(&belt)) {
        removeBag(&belt);
        sleep(2);
    }

    printf("All bags have been processed.\n");
}

int main() {
    printf("Welcome to the Curious Airport Baggage Handling Simulation!\n");
    simulateBaggageHandling();
    return 0;
}