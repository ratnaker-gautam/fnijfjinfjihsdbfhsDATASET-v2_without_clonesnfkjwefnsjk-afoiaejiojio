//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: grateful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define MAX_BAGS 100

typedef struct {
    int weight;
    int destination;
} Baggage;

typedef struct {
    int num_bags;
    Baggage bags[MAX_BAGS];
} Belt;

void initialize_belt(Belt *belt) {
    belt->num_bags = 0;
}

void add_baggage(Belt *belt, Baggage baggage) {
    if (belt->num_bags < MAX_BAGS) {
        belt->bags[belt->num_bags++] = baggage;
    }
}

void print_belt(Belt belt) {
    printf("Belt contains %d bags:\n", belt.num_bags);
    for (int i = 0; i < belt.num_bags; i++) {
        printf("Bag %d: weight %d, destination %d\n", i + 1, belt.bags[i].weight, belt.bags[i].destination);
    }
}

int main() {
    srand(time(NULL));

    Belt belt;
    initialize_belt(&belt);

    for (int i = 0; i < 10; i++) {
        Baggage baggage;
        baggage.weight = rand() % 100 + 1;
        baggage.destination = rand() % 10 + 1;
        add_baggage(&belt, baggage);
    }

    print_belt(belt);

    return 0;
}