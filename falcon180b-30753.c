//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_BAG_TYPES 10

typedef struct {
    int id;
    char destination[20];
    int num_bags;
} Flight;

typedef struct {
    int id;
    char type[20];
    int weight;
    int owner_flight_id;
} Bag;

Flight flights[MAX_FLIGHTS];
Bag bags[MAX_BAGS];

void generateFlights() {
    int i;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i + 1;
        sprintf(flights[i].destination, "City %d", i + 1);
        flights[i].num_bags = rand() % 50 + 1;
    }
}

void generateBags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i + 1;
        sprintf(bags[i].type, "Bag %d", i + 1);
        bags[i].weight = rand() % 50 + 1;
        bags[i].owner_flight_id = rand() % MAX_FLIGHTS + 1;
    }
}

int compareBags(const void *a, const void *b) {
    Bag *bag1 = (Bag *)a;
    Bag *bag2 = (Bag *)b;

    if (bag1->weight > bag2->weight)
        return 1;
    else if (bag1->weight < bag2->weight)
        return -1;
    else
        return 0;
}

void sortBagsByWeight() {
    qsort(bags, MAX_BAGS, sizeof(Bag), compareBags);
}

int main() {
    srand(time(NULL));

    generateFlights();
    generateBags();
    sortBagsByWeight();

    int i, j;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        printf("Flight %d is going to %s with %d bags.\n", flights[i].id, flights[i].destination, flights[i].num_bags);
        for (j = 0; j < flights[i].num_bags; j++) {
            int bag_id = bags[j].id;
            while (bags[bag_id].owner_flight_id!= flights[i].id)
                bag_id = (bag_id + 1) % MAX_BAGS;
            printf("Bag %d belongs to this flight.\n", bag_id + 1);
        }
    }

    return 0;
}