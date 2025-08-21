//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10

typedef struct {
    char flight_code[4];
    int arrival_time;
} Flight;

typedef struct {
    int id;
    char description[50];
    int weight;
    int arrival_time;
    Flight* belonging_flight;
} Bag;

Flight flights[MAX_FLIGHTS] = {{"A1", 120}, {"B2", 150}, {"C3", 180}, {"D4", 210}, {"E5", 240}, {"F6", 270}, {"G7", 300}, {"H8", 330}, {"I9", 360}, {"J0", 390}};
Bag bags[MAX_BAGS];
int num_bags = 0, num_arrived_bags = 0;

void add_bag(int weight, char* description, char* flight_code) {
    if (num_bags >= MAX_BAGS) {
        printf("Surprise! The airport has run out of capacity to handle more bags.\n");
        return;
    }

    strcpy(bags[num_bags].description, description);
    bags[num_bags].weight = weight;
    strcpy(bags[num_bags].belonging_flight->flight_code, flight_code);
    bags[num_bags].arrival_time = time(NULL);
    num_bags++;
}

void process_flight(Flight* flight) {
    if (num_arrived_bags < flight->arrival_time) {
        printf("Surprise! Flight %s arrived earlier than expected, but there are no bags yet.\n", flight->flight_code);
        return;
    }

    int num_bags_in_flight = 0;
    for (int i = 0; i < num_bags; i++) {
        if (strcmp(bags[i].belonging_flight->flight_code, flight->flight_code) == 0) {
            printf("Bag %d with description \"%s\" and weight %d from flight %s has been processed.\n", bags[i].id, bags[i].description, bags[i].weight, flight->flight_code);
            num_bags_in_flight++;
            bags[i].id = -1; // mark as processed
        }
    }

    if (num_bags_in_flight == 0) {
        printf("Surprise! Flight %s had no bags to process.\n", flight->flight_code);
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].belonging_flight = NULL;
    }

    for (int i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %s is arriving...\n", flights[i].flight_code);
        add_bag(rand() % 50 + 1, ("Bag of Surprises"), flights[i].flight_code);
        process_flight(&flights[i]);
    }

    return 0;
}