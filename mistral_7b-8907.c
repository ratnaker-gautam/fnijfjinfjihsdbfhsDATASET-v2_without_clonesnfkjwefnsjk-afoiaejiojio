//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000

typedef struct {
    int id;
    int weight;
    int fragility;
} Bag;

Bag bags[NUM_BAGS] = {0};

void add_bag(Bag new_bag) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == 0) {
            bags[i] = new_bag;
            break;
        }
    }
}

void handle_bags() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        int index = rand() % NUM_BAGS;
        Bag temp = bags[index];

        if (temp.weight > 50 || rand() % 2 == 0) { // Randomly select heavy or fragile bags
            int new_index = rand() % NUM_BAGS;
            bags[index] = bags[new_index];
            bags[new_index] = temp;
        }
    }
}

int main() {
    for (int i = 0; i < 10; i++) { // Add 10 sample bags to the array
        Bag new_bag = {.id = i + 1, .weight = rand() % 100 + 1, .fragility = rand() % 10 + 1};
        add_bag(new_bag);
    }

    for (int i = 0; i < 5; i++) { // Simulate 5 baggage handling cycles
        handle_bags();
        printf("Baggage handling cycle %d completed.\n", i + 1);
    }

    return 0;
}