//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_BAG_TYPES 5
#define MAX_BAG_SIZES 5
#define MAX_BAG_WEIGHTS 5
#define MAX_BAG_COULORS 5
#define MAX_BAG_DESTINATIONS 10
#define MAX_BAG_TAGS 1000

typedef struct {
    int type;
    int size;
    int weight;
    int color;
    char destination[20];
    char tag[10];
} Bag;

typedef struct {
    int num_bags;
    Bag bags[MAX_BAGS];
} Flight;

Flight flights[MAX_FLIGHTS];

void init_bags() {
    int i, j;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].num_bags = rand() % MAX_BAGS + 1;
        for (j = 0; j < flights[i].num_bags; j++) {
            flights[i].bags[j].type = rand() % MAX_BAG_TYPES;
            flights[i].bags[j].size = rand() % MAX_BAG_SIZES;
            flights[i].bags[j].weight = rand() % MAX_BAG_WEIGHTS;
            flights[i].bags[j].color = rand() % MAX_BAG_COULORS;
            sprintf(flights[i].bags[j].destination, "Flight %d", i+1);
            sprintf(flights[i].bags[j].tag, "Tag %d", j+1);
        }
    }
}

void print_flights() {
    int i, j;
    for (i = 0; i < MAX_FLIGHTS; i++) {
        if (flights[i].num_bags > 0) {
            printf("Flight %d:\n", i+1);
            for (j = 0; j < flights[i].num_bags; j++) {
                printf("  Bag %d: Type %d, Size %d, Weight %d, Color %d, Destination %s, Tag %s\n",
                       j+1, flights[i].bags[j].type, flights[i].bags[j].size, flights[i].bags[j].weight, flights[i].bags[j].color,
                       flights[i].bags[j].destination, flights[i].bags[j].tag);
            }
        }
    }
}

int main() {
    srand(time(NULL));
    init_bags();
    print_flights();
    return 0;
}