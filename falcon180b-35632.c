//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define NUM_DESTINATIONS 50

typedef struct {
    int id;
    char destination;
} Bag;

void generateBags(Bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + rand() % 26;
    }
}

void printBag(Bag bag) {
    printf("Bag %d destined for %c\n", bag.id, bag.destination);
}

void sortBags(Bag bags[], char dest) {
    int count[26] = {0};
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == dest) {
            count[bags[i].destination - 'A']++;
        }
    }
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == dest) {
            bags[i].id = count[bags[i].destination - 'A']++;
        }
    }
}

void distributeBags(Bag bags[], int carousel) {
    printf("Distributing bags for carousel %d...\n", carousel);
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == carousel) {
            printBag(bags[i]);
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generateBags(bags);

    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        char dest = 'A' + i;
        sortBags(bags, dest);
        distributeBags(bags, i + 1);
    }

    return 0;
}