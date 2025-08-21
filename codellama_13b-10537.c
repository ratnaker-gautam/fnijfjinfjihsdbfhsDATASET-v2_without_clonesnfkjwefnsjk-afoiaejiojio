//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: paranoid
// Airport Baggage Handling Simulation (Paranoid)
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Struct for passenger information
typedef struct {
    char name[20];
    int weight;
    int height;
    int checked_bags;
} Passenger;

// Struct for baggage information
typedef struct {
    char id[10];
    int weight;
} Baggage;

// Function to simulate baggage handling
void handle_baggage(Baggage* baggage, Passenger* passenger) {
    // Generate random delay
    int delay = rand() % 10;
    printf("Passenger %s is experiencing a delay of %d minutes.\n", passenger->name, delay);

    // Check baggage weight
    if (baggage->weight > 20) {
        printf("Baggage weight exceeds 20 kg, please declare extra baggage.\n");
        delay += 5;
    }

    // Check baggage size
    if (baggage->weight > 40) {
        printf("Baggage size exceeds 40 kg, please declare extra baggage.\n");
        delay += 10;
    }

    // Check passenger height
    if (passenger->height > 170) {
        printf("Passenger height exceeds 170 cm, please declare extra baggage.\n");
        delay += 15;
    }

    // Check passenger weight
    if (passenger->weight > 80) {
        printf("Passenger weight exceeds 80 kg, please declare extra baggage.\n");
        delay += 20;
    }

    // Check passenger checked bags
    if (passenger->checked_bags > 3) {
        printf("Passenger has more than 3 checked bags, please declare extra baggage.\n");
        delay += 25;
    }

    // Print total delay
    printf("Total delay for passenger %s is %d minutes.\n", passenger->name, delay);
}

int main() {
    srand(time(NULL));

    // Initialize passenger information
    Passenger passenger = {"John Doe", 70, 180, 2};
    Baggage baggage = {"BAG123", 30};

    // Simulate baggage handling
    handle_baggage(&baggage, &passenger);

    return 0;
}