//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_BAGS 100
#define MAX_DESTINATIONS 20
#define MAX_BAG_SIZE 100

typedef struct {
    int id;
    int destination;
    int size;
} Bag;

Bag bags[MAX_BAGS];
int num_bags;

int main() {
    printf("Welcome to the Airport Baggage Handling Simulation!\n");

    // Initialize bags
    num_bags = 0;
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % MAX_DESTINATIONS + 1;
        bags[i].size = rand() % MAX_BAG_SIZE + 1;
        num_bags++;
    }

    printf("Number of bags: %d\n", num_bags);

    // Sort bags by destination
    for (int i = 0; i < num_bags - 1; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[i].destination > bags[j].destination) {
                int temp_id = bags[i].id;
                bags[i].id = bags[j].id;
                bags[j].id = temp_id;

                temp_id = bags[i].destination;
                bags[i].destination = bags[j].destination;
                bags[j].destination = temp_id;

                temp_id = bags[i].size;
                bags[i].size = bags[j].size;
                bags[j].size = temp_id;
            }
        }
    }

    // Print sorted bags
    printf("Sorted bags:\n");
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: Destination %d, Size %d\n", bags[i].id, bags[i].destination, bags[i].size);
    }

    // Load bags onto planes
    for (int i = 0; i < num_bags; i++) {
        printf("Loading bag %d onto plane...\n", bags[i].id);
    }

    return 0;
}