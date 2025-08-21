//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_EVENTS 1000

typedef struct {
    char *eventName;
    double probability; // Probability expressed as a fraction (0.0 to 1.0)
} Event;

typedef struct {
    Event events[MAX_EVENTS];
    int count;
} ProbabilitySpace;

// Function to initialize the probability space
void initProbabilitySpace(ProbabilitySpace *space) {
    space->count = 0;
}

// Function to add an event to the probability space
void addEvent(ProbabilitySpace *space, char *eventName, double probability) {
    if (space->count < MAX_EVENTS) {
        space->events[space->count].eventName = eventName;
        space->events[space->count].probability = probability;
        space->count++;
    } else {
        printf("Error: Maximum number of events reached.\n");
    }
}

// Function to calculate the total probability of invasion
double calculateTotalProbability(ProbabilitySpace *space) {
    double totalProbability = 0.0;
    for (int i = 0; i < space->count; i++) {
        totalProbability += space->events[i].probability;
    }
    return totalProbability;
}

// Function to simulate an alien invasion occurrence based on probabilities
void simulateInvasion(ProbabilitySpace *space) {
    double totalProbability = calculateTotalProbability(space);
    double randomValue = (double)rand() / (double)RAND_MAX * totalProbability;
    double cumulativeProbability = 0.0;

    for (int i = 0; i < space->count; i++) {
        cumulativeProbability += space->events[i].probability;
        if (randomValue <= cumulativeProbability) {
            printf("Alien invasion event: %s occurred!\n", space->events[i].eventName);
            return;
        }
    }
    printf("Alien invasion event: No invasion occurred.\n");
}

// Function to display all events and their probabilities
void displayEvents(ProbabilitySpace *space) {
    printf("List of Alien Invasion Events:\n");
    for (int i = 0; i < space->count; i++) {
        printf("Event: %s | Probability: %.2f\n", space->events[i].eventName, space->events[i].probability);
    }
}

int main() {
    srand(time(0)); // Seeding the random number generator

    ProbabilitySpace space;
    initProbabilitySpace(&space);

    // Adding various alien invasion scenarios
    addEvent(&space, "Sudden Earthquake", 0.1);
    addEvent(&space, "Meteor Strike", 0.05);
    addEvent(&space, "Galactic Armada Arrival", 0.3);
    addEvent(&space, "Invasive Alien Species", 0.15);
    addEvent(&space, "UFO Sightings", 0.2);
    addEvent(&space, "Time Travel Missteps", 0.1);
    addEvent(&space, "Zombie Outbreak (thanks to aliens)", 0.1);
    
    displayEvents(&space);
    
    // Simulating alien invasion event
    simulateInvasion(&space);
    
    return 0;
}