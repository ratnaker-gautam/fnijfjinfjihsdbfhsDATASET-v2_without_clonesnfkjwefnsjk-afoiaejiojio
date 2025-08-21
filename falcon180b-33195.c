//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10

typedef struct {
    int destination;
    int status;
} Bag;

void shuffle_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        int j = rand() % num_bags;
        Bag temp = bags[i];
        bags[i] = bags[j];
        bags[j] = temp;
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }

    printf("Shuffling bags...\n");
    shuffle_bags(bags, NUM_BAGS);

    printf("Sorting bags by destination...\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }

    printf("Bags sorted by destination:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Destination %d\n", i + 1, bags[i].destination);
    }

    return 0;
}