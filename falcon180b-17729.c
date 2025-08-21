//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 50
#define BAG_TYPES 5
#define BAG_TYPES_STRINGS {"Red", "Blue", "Green", "Yellow", "Black"}
#define BAG_WEIGHT_LIMIT 20

typedef struct {
    int id;
    char type[10];
    int weight;
} Bag;

void generateBags(Bag bags[NUM_BAGS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].type[0] = '0' + rand() % BAG_TYPES;
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
    }
}

void displayBag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Bag Type: %s\n", bag.type);
    printf("Bag Weight: %d kg\n\n", bag.weight);
}

void sortBags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);
    printf("Unsorted Bags:\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        displayBag(bags[i]);
    }
    sortBags(bags);
    printf("\nSorted Bags by Weight (Ascending):\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        displayBag(bags[i]);
    }
    return 0;
}