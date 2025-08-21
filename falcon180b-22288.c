//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    char destination;
} Bag;

Bag bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + rand() % 10;
    }
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = 'A' + i;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d is going to %c\n", bag.id, bag.destination);
}

void sort_bags(Bag bags[], int num_bags, char destinations[]) {
    for (int i = 0; i < num_bags; i++) {
        int j;
        for (j = i + 1; j < num_bags; j++) {
            if (bags[j].destination < bags[i].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void deliver_bags(Bag bags[], int num_bags, char destinations[]) {
    for (int i = 0; i < num_bags; i++) {
        int index = -1;
        for (int j = 0; j < NUM_DESTINATIONS; j++) {
            if (destinations[j] == bags[i].destination) {
                index = j;
                break;
            }
        }
        if (index!= -1) {
            printf("Bag %d delivered to %c\n", bags[i].id, destinations[index]);
        } else {
            printf("Bag %d lost\n", bags[i].id);
        }
    }
}

int main() {
    init();
    sort_bags(bags, NUM_BAGS, destinations);
    deliver_bags(bags, NUM_BAGS, destinations);
    return 0;
}