//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_GATES 5
#define NUM_BAGS 50
#define MAX_BAG_SIZE 80
#define MIN_BAG_SIZE 20

typedef struct {
    int id;
    int size;
    int gate;
} Bag;

void init_bags(Bag bags[]) {
    int i;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].size = rand() % (MAX_BAG_SIZE - MIN_BAG_SIZE + 1) + MIN_BAG_SIZE;
        bags[i].gate = rand() % NUM_GATES;
    }
}

void print_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Size %d, Gate %d\n", bags[i].id, bags[i].size, bags[i].gate);
    }
}

void sort_bags(Bag bags[]) {
    int i, j;
    Bag temp;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].size > bags[j].size) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void handle_bag(Bag bag, int gate) {
    if (bag.size <= 50) {
        printf("Bag %d is small enough for gate %d.\n", bag.id, gate);
    } else {
        printf("Bag %d is too big for gate %d.\n", bag.id, gate);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    init_bags(bags);
    printf("Initial bags:\n");
    print_bags(bags);
    sort_bags(bags);
    printf("\nSorted bags by size:\n");
    print_bags(bags);
    int gate = 1;
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        handle_bag(bags[i], gate);
        gate++;
        if (gate > NUM_GATES) {
            gate = 1;
        }
    }
    return 0;
}