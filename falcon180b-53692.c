//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_DELAY 5

struct bag {
    int destination;
    int delay;
};

void generate_bags(struct bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].delay = rand() % MAX_BAG_DELAY;
    }
}

void sort_bags(struct bag *bags) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                struct bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void simulate_baggage_handling(struct bag *bags) {
    sort_bags(bags);

    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is being loaded onto the plane...\n", bags[i].destination);
        sleep(bags[i].delay);
        printf("Bag %d has been loaded onto the plane.\n", bags[i].destination);
    }

    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is being unloaded from the plane...\n", bags[i].destination);
        sleep(bags[i].delay);
        printf("Bag %d has been unloaded from the plane.\n", bags[i].destination);
    }
}

int main() {
    struct bag bags[NUM_BAGS];
    generate_bags(bags);
    simulate_baggage_handling(bags);

    return 0;
}