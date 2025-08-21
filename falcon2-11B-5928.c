//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CARRIERS 5
#define AIRPORT_SIZE (NUM_CARRIERS * NUM_BAGS)

typedef struct {
    char name[20];
    int weight;
} Bag;

typedef struct {
    int carrier;
    Bag bags[AIRPORT_SIZE];
} Carrier;

int main() {
    srand(time(NULL));
    
    Carrier carriers[NUM_CARRIERS];
    
    for (int i = 0; i < NUM_CARRIERS; i++) {
        carriers[i].carrier = i;
    }
    
    for (int i = 0; i < NUM_BAGS; i++) {
        char bagName[20];
        sprintf(bagName, "Bag %d", i + 1);
        
        int weight = rand() % 100 + 1;
        
        Bag newBag = {.name = bagName,.weight = weight };
        
        int carrierIndex = rand() % NUM_CARRIERS;
        carriers[carrierIndex].bags[i] = newBag;
    }
    
    for (int i = 0; i < NUM_CARRIERS; i++) {
        Carrier carrier = carriers[i];
        
        printf("Carrier %d has %d bags:\n", carrier.carrier, strlen(carrier.bags));
        
        for (int j = 0; j < NUM_BAGS; j++) {
            Bag bag = carrier.bags[j];
            printf("  %s - %d pounds\n", bag.name, bag.weight);
        }
        
        printf("\n");
    }
    
    return 0;
}