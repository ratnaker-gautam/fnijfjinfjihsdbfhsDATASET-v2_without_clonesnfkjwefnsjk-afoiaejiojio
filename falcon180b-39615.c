//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100

typedef struct {
    int flight_number;
    int destination;
    int baggage_count;
} Flight;

typedef struct {
    int id;
    int flight_number;
    int destination;
    int status;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].flight_number = i + 1;
        flights[i].destination = rand() % 10 + 1;
        flights[i].baggage_count = rand() % 5 + 1;
    }
}

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].flight_number = rand() % MAX_FLIGHTS + 1;
        bags[i].destination = flights[bags[i].flight_number - 1].destination;
        bags[i].status = 0;
    }
}

void sort_bags(int start, int end) {
    int i, j;
    Bag temp;
    for (i = start; i < end; i++) {
        for (j = i + 1; j <= end; j++) {
            if (bags[j].destination < bags[i].destination) {
                temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void print_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        if (bags[i].status == 0) {
            printf("Bag %d: Flight %d to %d\n", bags[i].id, bags[i].flight_number, bags[i].destination);
        }
    }
}

int main() {
    srand(time(NULL));
    generate_flights();
    generate_bags();
    sort_bags(0, MAX_BAGS - 1);
    print_bags();
    return 0;
}