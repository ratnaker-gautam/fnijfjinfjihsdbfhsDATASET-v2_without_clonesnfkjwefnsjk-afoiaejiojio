//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10
#define NUM_GATES 20
#define NUM_FLIGHTS 50

typedef struct {
    int id;
    int carousel;
    int gate;
    int flight;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];
int gates[NUM_GATES];
int flights[NUM_FLIGHTS];

void init() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].gate = rand() % NUM_GATES;
        bags[i].flight = rand() % NUM_FLIGHTS;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = i + 1;
    }

    for (i = 0; i < NUM_GATES; i++) {
        gates[i] = i + 1;
    }

    for (i = 0; i < NUM_FLIGHTS; i++) {
        flights[i] = i + 1;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Carousel %d -> Gate %d -> Flight %d\n", bag.id, bag.carousel, bag.gate, bag.flight);
}

void print_carousel(int carousel) {
    printf("Carousel %d:\n", carousel);
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == carousel) {
            print_bag(bags[i]);
        }
    }
}

void print_gate(int gate) {
    printf("Gate %d:\n", gate);
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].gate == gate) {
            print_bag(bags[i]);
        }
    }
}

void print_flight(int flight) {
    printf("Flight %d:\n", flight);
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].flight == flight) {
            print_bag(bags[i]);
        }
    }
}

int main() {
    init();

    int choice;

    while (1) {
        printf("1. Print baggage by carousel\n");
        printf("2. Print baggage by gate\n");
        printf("3. Print baggage by flight\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter carousel number: ");
            int carousel;
            scanf("%d", &carousel);
            print_carousel(carousel);
            break;
        case 2:
            printf("Enter gate number: ");
            int gate;
            scanf("%d", &gate);
            print_gate(gate);
            break;
        case 3:
            printf("Enter flight number: ");
            int flight;
            scanf("%d", &flight);
            print_flight(flight);
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}