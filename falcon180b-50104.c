//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define MAX_NAME_LENGTH 50

// Baggage structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int destination;
    int status;
} Baggage;

// Baggage status
#define IN_TRANSIT 0
#define ARRIVED 1
#define LOST 2

// Function prototypes
void generateBags(Baggage* bags);
void printBags(Baggage* bags);
int getRandomDest(void);
int getRandomStatus(void);
void moveBags(Baggage* bags);

int main() {
    Baggage bags[NUM_BAGS];
    generateBags(bags);

    // Print initial baggage status
    printf("Initial baggage status:\n");
    printBags(bags);

    // Move bags through the airport
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        moveBags(bags);
    }

    // Print final baggage status
    printf("\nFinal baggage status:\n");
    printBags(bags);

    return 0;
}

void generateBags(Baggage* bags) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        strcpy(bags[i].name, "Baggage ");
        int j = rand() % 100;
        bags[i].name[10] = '0' + j;
        bags[i].destination = getRandomDest();
        bags[i].status = IN_TRANSIT;
    }
}

void printBags(Baggage* bags) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("%s %d %d\n", bags[i].name, bags[i].destination, bags[i].status);
    }
}

int getRandomDest() {
    return rand() % NUM_DESTINATIONS;
}

int getRandomStatus() {
    return rand() % 3;
}

void moveBags(Baggage* bags) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        int dest = bags[i].destination;
        int status = bags[i].status;

        // Baggage has arrived at its destination
        if (status == IN_TRANSIT && dest == getRandomDest()) {
            bags[i].status = ARRIVED;
        }
        // Baggage is in transit
        else if (status == IN_TRANSIT) {
            int newDest = getRandomDest();
            if (newDest!= dest) {
                bags[i].destination = newDest;
            }
        }
        // Baggage is lost
        else if (status == LOST) {
            // Do nothing
        }
    }
}