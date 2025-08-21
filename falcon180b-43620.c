//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_BAGGAGES_PER_FLIGHT 200

typedef struct {
    int flight_number;
    int num_of_bags;
} Flight;

typedef struct {
    int bag_id;
    int flight_number;
    int destination;
} Baggage;

Flight flights[MAX_FLIGHTS];
Baggage baggages[MAX_BAGS];

void generate_flights() {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].num_of_bags = rand() % MAX_BAGGAGES_PER_FLIGHT + 1;
    }
}

void generate_baggage() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        baggages[i].bag_id = i + 1;
        baggages[i].flight_number = rand() % MAX_FLIGHTS + 1;
        baggages[i].destination = rand() % 26 + 'A';
    }
}

void print_flight_info(Flight flight) {
    printf("Flight %d carries %d bags.\n", flight.flight_number, flight.num_of_bags);
}

void print_baggage_info(Baggage baggage) {
    printf("Baggage %d belongs to flight %d and is destined for %c.\n", baggage.bag_id, baggage.flight_number, baggage.destination);
}

int main() {
    generate_flights();
    generate_baggage();

    int choice;
    do {
        printf("Airport Baggage Handling Simulation\n");
        printf("1. Print flight information\n");
        printf("2. Print baggage information\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int flight_number;
                printf("Enter flight number: ");
                scanf("%d", &flight_number);
                Flight* flight = &flights[flight_number - 1];
                print_flight_info(*flight);
                break;
            case 2:
                int baggage_id;
                printf("Enter baggage ID: ");
                scanf("%d", &baggage_id);
                Baggage* baggage = &baggages[baggage_id - 1];
                print_baggage_info(*baggage);
                break;
            case 3:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice!\n");
        }
    } while (choice!= 3);

    return 0;
}