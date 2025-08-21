//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_BAGGAGE 100
#define MAX_PASSENGERS 1000
#define MAX_SEATS 100

typedef struct {
    int id;
    char name[20];
    int seat_no;
} passenger;

typedef struct {
    int id;
    char name[20];
    int weight;
    char type[10];
} baggage;

void simulate_baggage_handling() {
    // Initialize variables
    int i, j, k;
    passenger passengers[MAX_PASSENGERS];
    baggage baggage[MAX_BAGGAGE];
    int seats[MAX_SEATS];

    // Generate random passengers
    for (i = 0; i < MAX_PASSENGERS; i++) {
        passengers[i].id = i + 1;
        passengers[i].seat_no = rand() % MAX_SEATS + 1;
        strcpy(passengers[i].name, "Passenger ");
        sprintf(passengers[i].name, "%s%d", passengers[i].name, passengers[i].id);
    }

    // Generate random baggage
    for (i = 0; i < MAX_BAGGAGE; i++) {
        baggage[i].id = i + 1;
        baggage[i].weight = rand() % 200 + 1;
        strcpy(baggage[i].type, "Luggage ");
        sprintf(baggage[i].type, "%s%d", baggage[i].type, baggage[i].id);
    }

    // Assign baggage to passengers
    for (i = 0; i < MAX_BAGGAGE; i++) {
        int passenger_id = rand() % MAX_PASSENGERS + 1;
        baggage[i].id = passenger_id;
    }

    // Print initial state
    printf("Initial state:\n");
    for (i = 0; i < MAX_PASSENGERS; i++) {
        printf("Passenger %d: %s (Seat %d)\n", passengers[i].id, passengers[i].name, passengers[i].seat_no);
    }
    for (i = 0; i < MAX_BAGGAGE; i++) {
        printf("Baggage %d: %s (%d kg, %s)\n", baggage[i].id, baggage[i].name, baggage[i].weight, baggage[i].type);
    }

    // Simulate baggage handling
    for (i = 0; i < MAX_PASSENGERS; i++) {
        for (j = 0; j < MAX_BAGGAGE; j++) {
            if (baggage[j].id == passengers[i].id) {
                int baggage_weight = baggage[j].weight;
                char baggage_type[10];
                strcpy(baggage_type, baggage[j].type);

                // Calculate baggage weight and type
                if (baggage_weight > 100) {
                    strcpy(baggage_type, "Heavy");
                } else if (baggage_weight > 50) {
                    strcpy(baggage_type, "Medium");
                } else {
                    strcpy(baggage_type, "Light");
                }

                // Print baggage information
                printf("Baggage %d: %s (%d kg, %s)\n", baggage[j].id, baggage[j].name, baggage_weight, baggage_type);

                // Update baggage weight and type
                baggage[j].weight = baggage_weight;
                strcpy(baggage[j].type, baggage_type);
            }
        }
    }

    // Print final state
    printf("Final state:\n");
    for (i = 0; i < MAX_PASSENGERS; i++) {
        printf("Passenger %d: %s (Seat %d)\n", passengers[i].id, passengers[i].name, passengers[i].seat_no);
    }
    for (i = 0; i < MAX_BAGGAGE; i++) {
        printf("Baggage %d: %s (%d kg, %s)\n", baggage[i].id, baggage[i].name, baggage[i].weight, baggage[i].type);
    }
}

int main() {
    srand(time(NULL));
    simulate_baggage_handling();
    return 0;
}