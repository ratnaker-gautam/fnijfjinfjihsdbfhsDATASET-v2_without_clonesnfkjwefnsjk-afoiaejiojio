//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100

typedef struct {
    int id;
    int weight;
    char color;
} Bag;

Bag bags[NUM_BAGS];

void generate_id(int* id) {
    *id = rand() % 10000 + 1;
}

void assign_color(int weight) {
    if (weight <= 5) {
        bags[weight-1].color = 'R';
    } else if (weight <= 10) {
        bags[weight-1].color = 'G';
    } else {
        bags[weight-1].color = 'B';
    }
}

void simulate_flight(int bag_index) {
    int turbulence = rand() % 10 + 1;
    bags[bag_index].weight += turbulence;
    printf("Flight %d: Bag %d weight increased by %d\n", rand() % 10 + 1, bags[bag_index].id, turbulence);
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        generate_id(&(bags[i].id));
        bags[i].weight = rand() % 50 + 1;
        assign_color(bags[i].weight);
        printf("Bag %d: ID %d, Color %c, Weight %d\n", i+1, bags[i].id, bags[i].color, bags[i].weight);
    }

    for (int flight = 1; flight <= 10; flight++) {
        int random_bag = rand() % NUM_BAGS;
        simulate_flight(random_bag);
    }

    printf("\nFinal weights after 10 flights:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: ID %d, Color %c, Weight %d\n", i+1, bags[i].id, bags[i].color, bags[i].weight);
    }

    return 0;
}