//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Sherlock Holmes
// Airport Baggage Handling Simulation
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <stdbool.h>

#define TOTAL_BAGGAGE 100
#define BAGGAGE_CAPACITY 200
#define HANDLING_TIME 10

typedef struct {
    int id;
    int weight;
    int destination;
} Baggage;

void printBaggage(Baggage b) {
    printf("Baggage %d: Weight = %d, Destination = %d\n", b.id, b.weight, b.destination);
}

void simulateBaggageHandling() {
    srand(time(NULL));

    Baggage baggage[TOTAL_BAGGAGE];
    for (int i = 0; i < TOTAL_BAGGAGE; i++) {
        baggage[i].id = i;
        baggage[i].weight = rand() % 50 + 1;
        baggage[i].destination = rand() % 3 + 1;
    }

    int current_weight = 0;
    int total_weight = 0;
    int handled_baggage = 0;
    bool is_overweight = false;

    while (handled_baggage < TOTAL_BAGGAGE) {
        if (current_weight + baggage[handled_baggage].weight <= BAGGAGE_CAPACITY) {
            current_weight += baggage[handled_baggage].weight;
            total_weight += baggage[handled_baggage].weight;
            handled_baggage++;
        } else {
            is_overweight = true;
            break;
        }
    }

    printf("Total handled baggage: %d\n", handled_baggage);
    printf("Total weight handled: %d\n", total_weight);
    printf("Is overweight: %s\n", is_overweight ? "true" : "false");
}

int main() {
    simulateBaggageHandling();
    return 0;
}