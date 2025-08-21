//Code Llama-13B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define NUM_PASSENGERS 100
#define MAX_BAGS 3
#define MAX_BAG_SIZE 20
#define MAX_WEIGHT 20
#define TICKET_TYPE_ADULT 0
#define TICKET_TYPE_CHILD 1
#define TICKET_TYPE_INFANT 2

typedef struct {
    int id;
    char name[50];
    int ticket_type;
    int bags;
    int weight;
} Passenger;

Passenger passengers[NUM_PASSENGERS];

void generate_passengers() {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        Passenger passenger;
        passenger.id = i;
        passenger.ticket_type = rand() % 3;
        passenger.bags = rand() % (MAX_BAGS + 1);
        passenger.weight = rand() % (MAX_WEIGHT + 1);
        strcpy(passenger.name, "Passenger ");
        strcat(passenger.name, (char)('A' + i));
        passengers[i] = passenger;
    }
}

void simulate_baggage_handling() {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        Passenger passenger = passengers[i];
        printf("Passenger %s: %d bags, %d kg\n", passenger.name, passenger.bags, passenger.weight);
        if (passenger.ticket_type == TICKET_TYPE_ADULT) {
            if (passenger.bags > MAX_BAGS) {
                printf("Excess bags: %d\n", passenger.bags - MAX_BAGS);
            }
        } else if (passenger.ticket_type == TICKET_TYPE_CHILD) {
            if (passenger.bags > MAX_BAGS) {
                printf("Excess bags: %d\n", passenger.bags - MAX_BAGS);
            }
            if (passenger.weight > MAX_WEIGHT) {
                printf("Overweight: %d kg\n", passenger.weight - MAX_WEIGHT);
            }
        } else if (passenger.ticket_type == TICKET_TYPE_INFANT) {
            if (passenger.bags > MAX_BAGS) {
                printf("Excess bags: %d\n", passenger.bags - MAX_BAGS);
            }
            if (passenger.weight > MAX_WEIGHT) {
                printf("Overweight: %d kg\n", passenger.weight - MAX_WEIGHT);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    generate_passengers();
    simulate_baggage_handling();
    return 0;
}