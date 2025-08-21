//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Define the structure for a baggage cart
typedef struct {
    int id;
    int position;
    int destination;
    struct BaggageCart* next;
} BaggageCart;

// Define the structure for the airport
typedef struct {
    BaggageCart* carts[5];
    int num_carts;
} Airport;

// Function to initialize an airport
void init_airport(Airport* airport) {
    airport->num_carts = 0;
    for (int i = 0; i < 5; i++) {
        airport->carts[i] = NULL;
    }
}

// Function to add a baggage cart to the airport
BaggageCart* add_cart(Airport* airport, int id, int position, int destination) {
    BaggageCart* new_cart = (BaggageCart*)malloc(sizeof(BaggageCart));
    new_cart->id = id;
    new_cart->position = position;
    new_cart->destination = destination;
    new_cart->next = NULL;

    if (airport->num_carts == 0) {
        airport->carts[0] = new_cart;
    } else {
        airport->carts[position % 5] = new_cart;
    }

    airport->num_carts++;

    return new_cart;
}

// Function to move the baggage carts to the departure gate
void move_carts(Airport* airport) {
    BaggageCart* current_cart = airport->carts[0];
    BaggageCart* next_cart;

    while (current_cart!= NULL) {
        next_cart = current_cart->next;
        if (current_cart->destination == 1) {
            current_cart->destination = 0;
        } else {
            current_cart->destination = 1;
        }
        current_cart = next_cart;
    }
}

// Function to print the status of the airport
void print_airport(Airport* airport) {
    printf("Airport status:\n");
    for (int i = 0; i < airport->num_carts; i++) {
        BaggageCart* cart = airport->carts[i];
        printf("Cart %d is at gate %d and going to gate %d\n", cart->id, cart->position, cart->destination);
    }
}

// Main function
int main() {
    Airport airport;
    init_airport(&airport);

    add_cart(&airport, 1, 0, 1);
    add_cart(&airport, 2, 1, 0);
    add_cart(&airport, 3, 2, 1);
    add_cart(&airport, 4, 3, 0);
    add_cart(&airport, 5, 4, 1);

    move_carts(&airport);
    print_airport(&airport);

    return 0;
}