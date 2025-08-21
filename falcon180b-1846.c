//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGGAGES 100
#define MAX_FLIGHTS 50

typedef struct {
    int id;
    int destination;
    int status;
} Flight;

typedef struct {
    int id;
    int flight_id;
    int destination;
    int status;
} Baggage;

Flight flights[MAX_FLIGHTS];
Baggage baggages[MAX_BAGGAGES];

void init_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i + 1;
        flights[i].destination = rand() % 100 + 1;
        flights[i].status = 0;
    }
}

void init_baggages() {
    int i;
    for (i = 0; i < MAX_BAGGAGES; i++) {
        baggages[i].id = i + 1;
        baggages[i].flight_id = rand() % MAX_FLIGHTS + 1;
        baggages[i].destination = rand() % 100 + 1;
        baggages[i].status = 0;
    }
}

void print_flight(Flight flight) {
    printf("Flight %d going to %d\n", flight.id, flight.destination);
}

void print_baggage(Baggage baggage) {
    printf("Baggage %d for flight %d going to %d\n", baggage.id, baggage.flight_id, baggage.destination);
}

int main() {
    srand(time(NULL));
    init_flights();
    init_baggages();

    int choice;
    while (1) {
        printf("1. Print flights\n");
        printf("2. Print baggages\n");
        printf("3. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // surrealist twist: flights are now represented by mythical creatures
                printf("The following mythical creatures are ready to depart:\n");
                int i;
                for (i = 0; i < MAX_FLIGHTS; i++) {
                    if (flights[i].status == 0) {
                        printf("- A majestic griffin bound for the land of eternal sunshine (Flight %d)\n", flights[i].id);
                    }
                }
                break;

            case 2:
                // surrealist twist: baggages are now represented by abstract concepts
                printf("The following abstract concepts are waiting to be loaded:\n");
                int j;
                for (j = 0; j < MAX_BAGGAGES; j++) {
                    if (baggages[j].status == 0) {
                        printf("- The essence of time traveling in a small red suitcase (Baggage %d)\n", baggages[j].id);
                    }
                }
                break;

            case 3:
                return 0;

            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}