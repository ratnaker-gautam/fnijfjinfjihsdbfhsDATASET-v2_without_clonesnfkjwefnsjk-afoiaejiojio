//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_DESTINATIONS 10
#define MAX_BAGS_PER_DESTINATION 100

typedef struct {
    int destination;
    int time_stamp;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;

void generate_bag(int destination) {
    bags[num_bags].destination = destination;
    bags[num_bags].time_stamp = time(NULL);
    num_bags++;
}

void sort_bags(void) {
    int i, j;
    Bag temp;

    for (i = 0; i < num_bags - 1; i++) {
        for (j = i + 1; j < num_bags; j++) {
            if (bags[i].time_stamp > bags[j].time_stamp) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main(void) {
    int i, j, destination;

    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        destination = rand() % NUM_DESTINATIONS;
        generate_bag(destination);
    }

    sort_bags();

    for (i = 0; i < num_bags; i++) {
        printf("Bag %d is destined for location %d and was generated at %s\n", i + 1, bags[i].destination, ctime(&bags[i].time_stamp));
    }

    return 0;
}