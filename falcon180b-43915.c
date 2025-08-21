//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_CAROUSELS 5

// Baggage structure
typedef struct {
    int id;
    char origin;
    char destination;
    int carousel;
} Baggage;

// Function prototypes
void generateBags(Baggage bags[]);
void printBag(Baggage bag);
void sortBags(Baggage bags[]);
void distributeBags(Baggage bags[]);
void simulateDelay(int delay);

int main() {
    Baggage bags[NUM_BAGS];
    generateBags(bags);
    sortBags(bags);
    distributeBags(bags);
    return 0;
}

// Generates random baggage with unique IDs, origins, destinations, and carousels
void generateBags(Baggage bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = rand() % 1000;
        bags[i].origin = 'A' + rand() % 26;
        bags[i].destination = 'A' + rand() % 26;
        bags[i].carousel = rand() % NUM_CAROUSELS;
    }
}

// Prints a baggage item
void printBag(Baggage bag) {
    printf("ID: %d\n", bag.id);
    printf("Origin: %c\n", bag.origin);
    printf("Destination: %c\n", bag.destination);
    printf("Carousel: %d\n", bag.carousel);
}

// Sorts the baggage by carousel
void sortBags(Baggage bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].carousel > bags[j].carousel) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Distributes the baggage to their respective carousels
void distributeBags(Baggage bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Distributing bag %d to carousel %d...\n", bags[i].id, bags[i].carousel);
        simulateDelay(rand() % 10); // Simulate random delay in distribution
        printf("Bag %d successfully distributed to carousel %d.\n", bags[i].id, bags[i].carousel);
    }
}

// Simulates a random delay in milliseconds
void simulateDelay(int delay) {
    int milliseconds = delay * 100;
    usleep(milliseconds);
}