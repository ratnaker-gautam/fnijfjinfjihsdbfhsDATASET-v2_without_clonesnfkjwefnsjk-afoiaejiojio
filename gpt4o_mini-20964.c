//GPT-4o-mini DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

#define MAX_BAGS 100
#define BAG_NAME_LEN 20
#define PROCESS_TIME 2

typedef enum {
    CHECKED_IN,
    LOADED,
    IN_FLIGHT,
    DELIVERED
} BagStatus;

typedef struct {
    int id;
    char name[BAG_NAME_LEN];
    BagStatus status;
} Baggage;

void simulateBaggageProcess(Baggage *bag) {
    printf("Processing baggage ID: %d (%s)\n", bag->id, bag->name);
    sleep(PROCESS_TIME);
    bag->status = LOADED;
    printf("Baggage ID %d is now LOADED.\n", bag->id);
    sleep(PROCESS_TIME);
    bag->status = IN_FLIGHT;
    printf("Baggage ID %d is IN FLIGHT.\n", bag->id);
    sleep(PROCESS_TIME);
    bag->status = DELIVERED;
    printf("Baggage ID %d has been DELIVERED.\n", bag->id);
    printf("------------------------------------\n");
}

void displayBagStatus(Baggage *bag) {
    printf("Baggage ID: %d\n", bag->id);
    printf("Baggage Name: %s\n", bag->name);
    switch(bag->status) {
        case CHECKED_IN:
            printf("Current Status: CHECKED IN\n");
            break;
        case LOADED:
            printf("Current Status: LOADED\n");
            break;
        case IN_FLIGHT:
            printf("Current Status: IN FLIGHT\n");
            break;
        case DELIVERED:
            printf("Current Status: DELIVERED\n");
            break;
    }
}

void initializeBaggage(Baggage *bags, int count) {
    for (int i = 0; i < count; i++) {
        bags[i].id = i + 1;
        snprintf(bags[i].name, BAG_NAME_LEN, "Bag_%d", i + 1);
        bags[i].status = CHECKED_IN;
    }
}

int main() {
    Baggage bags[MAX_BAGS];
    int baggageCount = 5;  // Change to simulate different number of bags

    initializeBaggage(bags, baggageCount);
    
    printf("Welcome to the Airport Baggage Handling Simulation\n");
    printf("Total Bags Checked In: %d\n", baggageCount);
    printf("------------------------------------\n");

    for (int i = 0; i < baggageCount; i++) {
        displayBagStatus(&bags[i]);
        simulateBaggageProcess(&bags[i]);
    }

    printf("All baggage processing completed!\n");
    
    return 0;
}