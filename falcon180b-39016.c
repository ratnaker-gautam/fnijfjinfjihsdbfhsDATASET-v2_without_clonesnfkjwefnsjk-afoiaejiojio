//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define MAX_BAGS 100
#define MAX_FLIGHTS 50

typedef struct {
    int flight_number;
    char origin[50];
    char destination[50];
} Flight;

typedef struct {
    int bag_id;
    int flight_number;
    char status;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];
int num_flights = 0;
int num_bags = 0;

void generate_flights() {
    srand(time(0));
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        sprintf(flights[i].origin, "City %d", rand() % 10 + 1);
        sprintf(flights[i].destination, "City %d", rand() % 10 + 1);
    }
    num_flights = MAX_FLIGHTS;
}

void generate_bags() {
    srand(time(0));
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].flight_number = rand() % num_flights + 1;
        bags[i].status = 'U';
    }
    num_bags = MAX_BAGS;
}

void print_flights() {
    printf("Flight Number\tOrigin\tDestination\n");
    for (int i = 0; i < num_flights; i++) {
        printf("%d\t%s\t%s\n", flights[i].flight_number, flights[i].origin, flights[i].destination);
    }
}

void print_bags() {
    printf("Bag ID\tFlight Number\tStatus\n");
    for (int i = 0; i < num_bags; i++) {
        printf("%d\t%d\t%c\n", bags[i].bag_id, bags[i].flight_number, bags[i].status);
    }
}

int main() {
    generate_flights();
    generate_bags();
    print_flights();
    print_bags();
    return 0;
}