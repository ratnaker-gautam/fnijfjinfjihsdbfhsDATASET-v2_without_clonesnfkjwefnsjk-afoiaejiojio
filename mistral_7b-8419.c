//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: mind-bending
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>

#define MAX_FLIGHTS 100
#define MAX_BAGS_PER_FLIGHT 15
#define MAX_BAGS 1500
#define BELT_SPEED 3
#define BELT_LENGTH 50
#define CONVEYOR_WIDTH 10
#define CONVEYOR_HEIGHT 10

typedef struct {
    int id;
    char destination[5];
} Flight;

typedef struct {
    int id;
    int weight;
} Bag;

typedef struct {
    Flight flight;
    Bag bags[MAX_BAGS_PER_FLIGHT];
} Plane;

typedef struct {
    int x, y, z;
    int weight;
} BagOnConveyor;

Plane planes[MAX_FLIGHTS];
BagOnConveyor bagsOnConveyor[MAX_BAGS];
int numBagsOnConveyor = 0;

void generateFlights() {
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        planes[i].flight.id = i + 1;
        strcpy(planes[i].flight.destination, "ABC");

        for (int j = 0; j < MAX_BAGS_PER_FLIGHT; j++) {
            planes[i].bags[j].id = j + 1;
            planes[i].bags[j].weight = rand() % 51 + 5;
        }
    }
}

void loadBagsOnConveyor() {
    srand(time(NULL));

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        for (int j = 0; j < MAX_BAGS_PER_FLIGHT; j++) {
            BagOnConveyor bag;
            bag.x = i % CONVEYOR_WIDTH;
            bag.y = i / CONVEYOR_WIDTH;
            bag.z = j;
            bag.weight = planes[i].bags[j].weight;

            bagsOnConveyor[numBagsOnConveyor] = bag;
            numBagsOnConveyor++;
        }
    }
}

void simulateBaggageHandling() {
    int beltPosition = 0;

    while (numBagsOnConveyor > 0) {
        for (int i = 0; i < BELT_SPEED; i++) {
            if (beltPosition + CONVEYOR_WIDTH < numBagsOnConveyor) {
                printf("Bag %d (%d kg) from plane %d,%d is being scanned.\n", bagsOnConveyor[beltPosition].weight, bagsOnConveyor[beltPosition].weight, beltPosition / CONVEYOR_WIDTH + 1, beltPosition % CONVEYOR_WIDTH + 1);
                usleep(100000); // Simulate scanning time
                beltPosition++;
            } else {
                break;
            }
        }

        if (beltPosition < numBagsOnConveyor) {
            printf("Belt jammed! Please contact maintenance.\n");
            exit(EXIT_FAILURE);
        } else {
            numBagsOnConveyor--;
        }
    }

    printf("All bags have been processed.\n");
}

int main() {
    generateFlights();
    loadBagsOnConveyor();
    simulateBaggageHandling();

    return EXIT_SUCCESS;
}