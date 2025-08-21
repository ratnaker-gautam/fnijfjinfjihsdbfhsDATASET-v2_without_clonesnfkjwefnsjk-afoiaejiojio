//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_BAGGAGES 3
#define BAGGAGE_SIZE 50

typedef struct {
    int id;
    char destination;
} Baggage;

Baggage bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS];
int destinationCounts[NUM_DESTINATIONS] = {0};

void initialize() {
    srand(time(0));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = 'A' + (char) (rand() % 10);
    }

    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i] = 'A' + i;
    }
}

void printDestinations() {
    printf("Destinations:\n");
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        printf("%c - %d bags\n", destinations[i], destinationCounts[i]);
    }
}

void sortBags(Baggage bags[], int n) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            if (bags[j].destination > bags[j + 1].destination) {
                Baggage temp = bags[j];
                bags[j] = bags[j + 1];
                bags[j + 1] = temp;
            }
        }
    }
}

void distributeBags(Baggage bags[], int n) {
    for (int i = 0; i < n; i++) {
        int index = bags[i].destination - 'A';
        destinationCounts[index]++;
        printf("%c bag %d delivered to destination %c\n", bags[i].destination, bags[i].id, destinations[index]);
    }
}

int main() {
    initialize();
    sortBags(bags, NUM_BAGS);
    distributeBags(bags, NUM_BAGS);
    printDestinations();

    return 0;
}