//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_NAME_LEN 20

struct bag {
    int id;
    char name[MAX_NAME_LEN];
    char destination[MAX_NAME_LEN];
};

struct flight {
    int id;
    char airline[MAX_NAME_LEN];
    struct bag bags[MAX_BAGS];
    int num_bags;
};

void print_bags(struct bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: Owner %s, Destination %s\n", bags[i].id, bags[i].name, bags[i].destination);
    }
}

void simulate_arrival(struct flight *flights, int num_flights) {
    for (int i = 0; i < num_flights; i++) {
        printf("\nFlight %s arrived\n", flights[i].airline);
        printf("Bags are being unloaded...\n");

        int num_bags = rand() % 50 + 50; // Random number of bags between 50 and 100
        flights[i].num_bags = num_bags;

        printf("Total %d bags to be handled\n", num_bags);

        for (int j = 0; j < num_bags; j++) {
            strcpy(flights[i].bags[j].name, "Passenger");
            strcpy(flights[i].bags[j].destination, flights[i].airline);
            flights[i].bags[j].id = j + 1;

            printf("Bag %d: Owner %s, Destination %s\n", flights[i].bags[j].id, flights[i].bags[j].name, flights[i].bags[j].destination);
        }
    }
}

int main() {
    srand(time(NULL));

    struct flight flights[MAX_FLIGHTS];

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        strcpy(flights[i].airline, "Airline X");
    }

    simulate_arrival(flights, MAX_FLIGHTS);

    printf("\nBags are now being sorted and sent to their respective destinations:\n");

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        print_bags(flights[i].bags, flights[i].num_bags);
    }

    return 0;
}