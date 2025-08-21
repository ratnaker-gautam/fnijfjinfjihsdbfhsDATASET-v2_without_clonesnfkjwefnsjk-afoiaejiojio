//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DESTINATION 20

typedef struct {
    int bag_id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

void generate_bags(void) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
        num_bags++;
    }
}

void sort_bags_by_destination(void) {
    int i, j;
    Bag temp;
    for (i = 0; i < num_bags; i++) {
        for (j = i + 1; j < num_bags; j++) {
            if (bags[i].destination > bags[j].destination) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void print_bags(void) {
    int i;
    for (i = 0; i < num_bags; i++) {
        printf("Bag %d is going to destination %d.\n", bags[i].bag_id, bags[i].destination);
    }
}

int main(void) {
    srand(time(NULL));
    generate_bags();
    sort_bags_by_destination();
    print_bags();
    return 0;
}