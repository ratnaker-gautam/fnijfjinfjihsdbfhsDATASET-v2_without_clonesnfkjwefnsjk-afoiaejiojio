//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 5

typedef struct {
    int id;
    char destination[20];
    int priority;  // Priority level of baggage
} Baggage;

typedef struct {
    Baggage bags[MAX_BAGS];
    int count;
} BaggageHandlingSystem;

void initializeSystem(BaggageHandlingSystem *system) {
    system->count = 0;
}

void addBaggage(BaggageHandlingSystem *system, const char *destination, int priority) {
    if (system->count >= MAX_BAGS) {
        printf("Baggage handling system is full!\n");
        return;
    }
    system->bags[system->count].id = system->count + 1;
    strncpy(system->bags[system->count].destination, destination, sizeof(system->bags[system->count].destination) - 1);
    system->bags[system->count].priority = priority;
    system->count++;
    printf("Baggage ID %d added for destination %s with priority %d\n", system->count, destination, priority);
}

void sortBaggage(BaggageHandlingSystem *system) {
    for (int i = 0; i < system->count - 1; i++) {
        for (int j = 0; j < system->count - i - 1; j++) {
            if (system->bags[j].priority < system->bags[j + 1].priority) {
                // Swap the bags
                Baggage temp = system->bags[j];
                system->bags[j] = system->bags[j + 1];
                system->bags[j + 1] = temp;
            }
        }
    }
    printf("Baggage has been sorted by priority.\n");
}

void retrieveBaggage(BaggageHandlingSystem *system) {
    if (system->count == 0) {
        printf("No baggage to retrieve!\n");
        return;
    }
    printf("Retrieving baggage:\n");
    for (int i = 0; i < system->count; i++) {
        printf("Baggage ID %d: Destination: %s, Priority: %d\n", system->bags[i].id, system->bags[i].destination, system->bags[i].priority);
    }
    system->count = 0;  // All retrieved
    printf("All baggage retrieved!\n");
}

int main() {
    BaggageHandlingSystem system;
    initializeSystem(&system);

    addBaggage(&system, "New York", 3);
    addBaggage(&system, "Los Angeles", 2);
    addBaggage(&system, "Chicago", 4);
    addBaggage(&system, "Houston", 1);
    addBaggage(&system, "Miami", 5);
    
    sortBaggage(&system);

    retrieveBaggage(&system);

    return 0;
}