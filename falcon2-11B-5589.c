//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the structure for a passenger
struct Passenger {
    int id;
    char name[50];
    char destination[50];
};

// Define the structure for a bag
struct Bag {
    int id;
    char destination[50];
    char origin[50];
    struct Passenger* passenger;
};

// Function to generate random IDs for passengers and bags
void generate_ids(int num_passengers, int num_bags, struct Passenger* passengers, struct Bag* bags) {
    srand(time(0));

    for (int i = 0; i < num_passengers; i++) {
        passengers[i].id = rand() % 1000;
        strcpy(passengers[i].name, "Passenger ");
        strcpy(passengers[i].destination, "Destination");
    }

    for (int i = 0; i < num_bags; i++) {
        bags[i].id = rand() % 1000;
        strcpy(bags[i].destination, "Destination");
        strcpy(bags[i].origin, "Origin");
        bags[i].passenger = malloc(sizeof(struct Passenger));
        strcpy(bags[i].passenger->name, "Passenger ");
        strcpy(bags[i].passenger->destination, "Destination");
    }
}

// Function to simulate baggage handling
void simulate_handling(struct Bag* bags, int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: %s -> %s\n", bags[i].id, bags[i].destination, bags[i].origin);
    }
}

int main() {
    // Generate random IDs for passengers and bags
    struct Passenger passengers[10];
    struct Bag bags[10];
    generate_ids(10, 10, passengers, bags);

    // Simulate baggage handling
    printf("Passengers:\n");
    for (int i = 0; i < 10; i++) {
        printf("Passenger %d: %s\n", passengers[i].id, passengers[i].name);
    }

    printf("\nBags:\n");
    simulate_handling(bags, 10);

    return 0;
}