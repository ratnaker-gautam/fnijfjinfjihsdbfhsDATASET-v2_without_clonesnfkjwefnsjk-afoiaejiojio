//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAG_WAIT_TIME 5000 // 5 seconds

typedef struct {
    int destination;
    int weight;
    int wait_time;
} Bag;

void generate_bags(Bag bags[]) {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].weight = rand() % 100;
        bags[i].wait_time = MAX_BAG_WAIT_TIME;
    }
}

void sort_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags - 1; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void print_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: %d kg, destination %d, wait time %d ms\n", i+1, bags[i].weight, bags[i].destination, bags[i].wait_time);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generate_bags(bags);
    sort_bags(bags, NUM_BAGS);
    print_bags(bags, NUM_BAGS);

    return 0;
}