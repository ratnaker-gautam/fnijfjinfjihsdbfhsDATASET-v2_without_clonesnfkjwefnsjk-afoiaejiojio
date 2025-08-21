//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_CARRIERS 10

typedef struct {
    int id;
    int weight;
    int destination;
} Bag;

typedef struct {
    int id;
    int capacity;
    int current_load;
    int destination;
} Carrier;

Bag bags[MAX_BAGS];
Carrier carriers[MAX_CARRIERS];

int main() {
    srand(time(NULL));

    // Initialize bags
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 10 + 1;
        bags[i].destination = rand() % 10;
    }

    // Initialize carriers
    for (int i = 0; i < MAX_CARRIERS; i++) {
        carriers[i].id = i;
        carriers[i].capacity = rand() % 20 + 1;
        carriers[i].current_load = 0;
        carriers[i].destination = rand() % 10;
    }

    // Simulate baggage handling
    while (1) {
        // Check if all bags have been loaded
        int all_bags_loaded = 1;
        for (int i = 0; i < MAX_BAGS; i++) {
            if (bags[i].destination != carriers[bags[i].destination].destination || bags[i].weight > carriers[bags[i].destination].capacity - carriers[bags[i].destination].current_load) {
                all_bags_loaded = 0;
                break;
            }
        }
        if (all_bags_loaded) {
            break;
        }

        // Load bags onto carriers
        for (int i = 0; i < MAX_BAGS; i++) {
            if (bags[i].destination == carriers[bags[i].destination].destination && bags[i].weight <= carriers[bags[i].destination].capacity - carriers[bags[i].destination].current_load) {
                carriers[bags[i].destination].current_load += bags[i].weight;
            }
        }

        // Unload bags from carriers
        for (int i = 0; i < MAX_CARRIERS; i++) {
            if (carriers[i].current_load == 0) {
                continue;
            }
            for (int j = 0; j < MAX_BAGS; j++) {
                if (bags[j].destination == carriers[i].destination && bags[j].weight <= carriers[i].capacity - carriers[i].current_load) {
                    carriers[i].current_load -= bags[j].weight;
                }
            }
        }
    }

    // Print the final state of the system
    printf("Bags:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: weight %d, destination %d\n", bags[i].id, bags[i].weight, bags[i].destination);
    }

    printf("\nCarriers:\n");
    for (int i = 0; i < MAX_CARRIERS; i++) {
        printf("Carrier %d: capacity %d, current load %d, destination %d\n", carriers[i].id, carriers[i].capacity, carriers[i].current_load, carriers[i].destination);
    }

    return 0;
}