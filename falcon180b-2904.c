//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_DESTINATIONS 50
#define MAX_FLIGHTS 100

typedef struct {
    int flight_number;
    char origin;
    char destination;
} Flight;

typedef struct {
    int bag_id;
    char destination;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;

    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].origin = 'A' + (rand() % 26);
        flights[i].destination = 'A' + (rand() % 26);
    }
}

void generate_bags() {
    int i;

    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].destination = 'A' + (rand() % 26);
    }
}

void print_flight(Flight flight) {
    printf("Flight %d: Origin %c, Destination %c\n", flight.flight_number, flight.origin, flight.destination);
}

void print_bag(Bag bag) {
    printf("Bag %d: Destination %c\n", bag.bag_id, bag.destination);
}

int main() {
    srand(time(NULL));

    generate_flights();
    generate_bags();

    int choice;

    while (1) {
        printf("\nAirport Baggage Handling Simulation\n");
        printf("1. Print Flights\n");
        printf("2. Print Bags\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("\nFlights:\n");
                int j;
                for (j = 0; j < MAX_FLIGHTS; j++) {
                    print_flight(flights[j]);
                }
                break;
            case 2:
                printf("\nBags:\n");
                for (int k = 0; k < MAX_BAGS; k++) {
                    print_bag(bags[k]);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}