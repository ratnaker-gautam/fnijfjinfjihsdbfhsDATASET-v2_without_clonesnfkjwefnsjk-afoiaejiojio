//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define MAX_BAGS 100
#define LOADING_AREA 5
#define CHECKED_IN 1
#define LOADED 2

typedef struct {
    int id;
    int status; // 0: arriving, 1: checked-in, 2: loaded
} Bag;

Bag bags[MAX_BAGS];
int bagCount = 0;

void initializeBags() {
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].status = 0; // All bags are initially arriving
    }
}

void checkInBag(int index) {
    if (index < bagCount) {
        bags[index].status = CHECKED_IN;
        printf("Bag %d checked in.\n", bags[index].id);
    }
}

void loadBagsOntoPlane() {
    printf("Loading bags onto the plane...\n");
    for (int i = 0; i < LOADING_AREA && i < bagCount; i++) {
        if (bags[i].status == CHECKED_IN) {
            bags[i].status = LOADED;
            printf("Bag %d loaded onto the plane.\n", bags[i].id);
        }
    }
}

void displayBags() {
    printf("\nCurrent Bag Status:\n");
    for (int i = 0; i < bagCount; i++) {
        printf("Bag ID: %d, Status: ", bags[i].id);
        if (bags[i].status == 0)
            printf("Arriving\n");
        else if (bags[i].status == CHECKED_IN)
            printf("Checked-In\n");
        else if (bags[i].status == LOADED)
            printf("Loaded\n");
    }
}

void simulateArrival() {
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[bagCount].status = 0; // Setting the status as arriving
        printf("Bag %d has arrived at the airport.\n", bags[bagCount].id);
        bagCount++;
        usleep(200000); // Simulate time taken for bags to arrive
        checkInBag(bagCount - 1);

        if (bagCount % LOADING_AREA == 0) {
            loadBagsOntoPlane();
        }
        displayBags();
    }
}

int main() {
    srand(time(NULL));  // Initialize random seed
    initializeBags();
    simulateArrival();
    
    printf("\nAll bags processed. Simulation complete.\n");
    return 0;
}