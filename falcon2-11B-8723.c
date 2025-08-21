//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Define a struct for an airport baggage item
typedef struct {
    int id;
    int weight;
    char owner[50];
} Baggage;

// Global array to store all baggage items
Baggage baggage[100];

// Function to add a new baggage item to the array
void add_baggage(int id, int weight, char* owner) {
    Baggage new_baggage;
    new_baggage.id = id;
    new_baggage.weight = weight;
    strcpy(new_baggage.owner, owner);
    baggage[id] = new_baggage;
}

// Function to remove a baggage item from the array based on its ID
void remove_baggage(int id) {
    for (int i = 0; i < sizeof(baggage); i++) {
        if (baggage[i].id == id) {
            for (int j = i; j < sizeof(baggage) - 1; j++) {
                baggage[j] = baggage[j+1];
            }
            break;
        }
    }
}

// Function to calculate the total weight of all the baggage items in the array
int get_total_weight() {
    int total_weight = 0;
    for (int i = 0; i < sizeof(baggage); i++) {
        total_weight += baggage[i].weight;
    }
    return total_weight;
}

int main() {
    add_baggage(1, 50, "John Doe");
    add_baggage(2, 30, "Jane Smith");
    add_baggage(3, 40, "Bob Johnson");

    printf("Total weight of all baggage: %d\n", get_total_weight());

    remove_baggage(1);

    printf("Total weight of all baggage after removing item 1: %d\n", get_total_weight());

    return 0;
}