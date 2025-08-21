//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 5

typedef struct {
    int id;
    char destination;
    int num_bags;
} Flight;

typedef struct {
    int id;
    char type;
    int weight;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generate_flights() {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i + 1;
        flights[i].destination = 'A' + (rand() % 26);
        flights[i].num_bags = rand() % 10 + 1;
    }
}

void generate_bags() {
    int i;
    srand(time(NULL));
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].type = 'A' + (rand() % 26);
        bags[i].weight = rand() % 50 + 1;
    }
}

void print_flights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d: Destination - %c, Number of bags - %d\n", flights[i].id, flights[i].destination, flights[i].num_bags);
    }
}

void print_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        printf("Bag %d: Type - %c, Weight - %d kg\n", bags[i].id, bags[i].type, bags[i].weight);
    }
}

int main() {
    generate_flights();
    generate_bags();
    print_flights();
    print_bags();
    return 0;
}