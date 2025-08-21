//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CONVEYORS 5

typedef struct bag {
    int id;
    int weight;
    int destination;
} bag;

typedef struct conveyor {
    int id;
    int speed;
    int capacity;
    bag *bags[NUM_BAGS];
    int num_bags;
} conveyor;

void print_bag(bag *bag) {
    printf("Bag %d: weight %d, destination %d\n", bag->id, bag->weight, bag->destination);
}

void print_conveyor(conveyor *conveyor) {
    printf("Conveyor %d: speed %d, capacity %d, num_bags %d\n", conveyor->id, conveyor->speed, conveyor->capacity, conveyor->num_bags);
    for (int i = 0; i < conveyor->num_bags; i++) {
        print_bag(conveyor->bags[i]);
    }
}

int main() {
    srand(time(NULL));

    // Create bags
    bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 100;
        bags[i].destination = rand() % NUM_CONVEYORS;
    }

    // Create conveyors
    conveyor conveyors[NUM_CONVEYORS];
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        conveyors[i].id = i;
        conveyors[i].speed = rand() % 100;
        conveyors[i].capacity = rand() % 100;
        conveyors[i].num_bags = 0;
    }

    // Simulate baggage handling
    for (int i = 0; i < NUM_BAGS; i++) {
        // Find the conveyor with the shortest queue
        int min_queue_length = NUM_BAGS;
        int min_queue_conveyor = -1;
        for (int j = 0; j < NUM_CONVEYORS; j++) {
            if (conveyors[j].num_bags < min_queue_length) {
                min_queue_length = conveyors[j].num_bags;
                min_queue_conveyor = j;
            }
        }

        // Add the bag to the conveyor
        conveyors[min_queue_conveyor].bags[conveyors[min_queue_conveyor].num_bags] = &bags[i];
        conveyors[min_queue_conveyor].num_bags++;
    }

    // Print the conveyors
    for (int i = 0; i < NUM_CONVEYORS; i++) {
        print_conveyor(&conveyors[i]);
    }

    return 0;
}