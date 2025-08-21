//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 10
#define BAG_WEIGHT 50
#define BAG_VALUE 1000

typedef struct {
    int destination;
    int weight;
    int value;
} Bag;

Bag bags[NUM_BAGS];
int destination_weights[NUM_DESTINATIONS];

void generate_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % BAG_WEIGHT + 1;
        bags[i].value = rand() % BAG_VALUE + 1;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d, Weight %d kg, Value $%d\n", i+1, bags[i].destination, bags[i].weight, bags[i].value);
    }
}

void sort_bags_by_weight() {
    for (int i = 0; i < NUM_BAGS-1; i++) {
        for (int j = i+1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void distribute_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        destination_weights[bags[i].destination] += bags[i].weight;
    }
}

void print_destinations() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("Destination %d: Total Weight %d kg\n", i+1, destination_weights[i]);
    }
}

int main() {
    srand(time(NULL));
    generate_bags();
    print_bags();
    sort_bags_by_weight();
    distribute_bags();
    print_destinations();
    return 0;
}