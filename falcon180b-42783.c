//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_BAGGAGE_CARTS 5
#define MAX_BAGS_PER_CART 20
#define MAX_BAGS_PER_DESTINATION 50

typedef struct {
    int destination;
    int num_bags;
} Destination;

typedef struct {
    int num_bags;
} BaggageCart;

void shuffle_array(int arr[], int n) {
    int i, j, temp;
    for (i = 0; i < n; i++) {
        j = rand() % n;
        temp = arr[i];
        arr[i] = arr[j];
        arr[j] = temp;
    }
}

void print_array(int arr[], int n) {
    int i;
    for (i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

int main() {
    int i, j, k, l, m, n;
    int bags[NUM_BAGS];
    Destination destinations[NUM_DESTINATIONS];
    BaggageCart carts[NUM_BAGGAGE_CARTS];
    srand(time(NULL));

    // Generate random destinations and number of bags
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        destinations[i].destination = rand() % NUM_DESTINATIONS;
        destinations[i].num_bags = rand() % MAX_BAGS_PER_DESTINATION + 1;
    }

    // Generate random number of bags
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i] = rand() % (MAX_BAGS_PER_DESTINATION - 1) + 1;
    }

    // Sort bags by destination
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        for (j = 0; j < NUM_BAGS; j++) {
            if (bags[j] == destinations[i].num_bags) {
                bags[j] = -1;
                destinations[i].num_bags = 0;
                break;
            }
        }
    }

    // Assign bags to carts
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i]!= -1) {
            for (j = 0; j < NUM_BAGGAGE_CARTS; j++) {
                if (carts[j].num_bags < MAX_BAGS_PER_CART) {
                    carts[j].num_bags++;
                    bags[i] = -1;
                    break;
                }
            }
        }
    }

    // Print results
    printf("Bags sorted by destination:\n");
    for (i = 0; i < NUM_DESTINATIONS; i++) {
        print_array(destinations[i].destination, destinations[i].num_bags);
    }

    printf("\nBags assigned to carts:\n");
    for (i = 0; i < NUM_BAGGAGE_CARTS; i++) {
        print_array(carts[i].num_bags, MAX_BAGS_PER_CART);
    }

    return 0;
}