//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_PASSENGERS 10
#define NUM_CAROUSELS 3

typedef struct {
    int id;
    int weight;
    char *destination;
} Bag;

typedef struct {
    char *name;
    int num_bags;
} Passenger;

Bag bags[NUM_BAGS];
Passenger passengers[NUM_PASSENGERS];

void generate_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % 50 + 1;
        bags[i].destination = (char *)malloc(10 * sizeof(char));
        sprintf(bags[i].destination, "Destination %d", i + 1);
    }
}

void generate_passengers() {
    for (int i = 0; i < NUM_PASSENGERS; i++) {
        passengers[i].name = (char *)malloc(20 * sizeof(char));
        sprintf(passengers[i].name, "Passenger %d", i + 1);
        passengers[i].num_bags = rand() % 5 + 1;
    }
}

void print_bag(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Weight: %d kg\n", bag.weight);
    printf("Destination: %s\n", bag.destination);
}

void print_passenger(Passenger passenger) {
    printf("Name: %s\n", passenger.name);
    printf("Number of bags: %d\n", passenger.num_bags);
}

int main() {
    generate_bags();
    generate_passengers();

    int num_carousels = rand() % NUM_CAROUSELS + 1;
    printf("There are %d carousels available today.\n", num_carousels);

    for (int i = 0; i < num_carousels; i++) {
        printf("Carousel %d:\n", i + 1);
        for (int j = 0; j < NUM_BAGS; j++) {
            if (bags[j].destination[0] == 'D' && bags[j].destination[1] == 'e' && bags[j].destination[2] =='s' && bags[j].destination[3] == 't' && bags[j].destination[4] == 'i' && bags[j].destination[5] == 'n' && bags[j].destination[6] == 'a' && bags[j].destination[7] == 't' && bags[j].destination[8] == 'i' && bags[j].destination[9] == 'o' && bags[j].destination[10] == 'n' && bags[j].destination[11] == '\0') {
                printf("Bag %d is going to Destination.\n", j + 1);
            } else {
                printf("Bag %d is going to Carousel %d.\n", j + 1, i + 1);
            }
        }
    }

    return 0;
}