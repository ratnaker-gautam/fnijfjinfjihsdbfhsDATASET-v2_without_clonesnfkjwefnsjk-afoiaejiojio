//MISTRAL-7B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_AIRCRAFT 5

struct Bag {
    int id;
    char destination[50];
    int weight;
};

struct Aircraft {
    int id;
    int capacity;
    int current_weight;
    int num_bags;
    struct Bag bags[MAX_BAGS];
};

void generate_bags(struct Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; ++i) {
        bags[i].id = i + 1;
        sprintf(bags[i].destination, "City%d", rand() % 10 + 1);
        bags[i].weight = rand() % 50 + 1;
    }
}

void print_aircraft(struct Aircraft aircraft) {
    printf("Aircraft %d:\n", aircraft.id);
    printf("Capacity: %d kg\n", aircraft.capacity);
    printf("Current weight: %d kg\n", aircraft.current_weight);
    printf("Number of bags: %d\n", aircraft.num_bags);
    for (int i = 0; i < aircraft.num_bags; ++i) {
        printf("Bag %d (%s): %d kg\n", aircraft.bags[i].id, aircraft.bags[i].destination, aircraft.bags[i].weight);
    }
}

int main() {
    srand(time(NULL));

    struct Bag all_bags[MAX_BAGS];
    int num_bags = 50;

    generate_bags(all_bags, num_bags);

    struct Aircraft aircrafts[MAX_AIRCRAFT];
    int num_aircrafts = 3;

    for (int i = 0; i < num_aircrafts; ++i) {
        aircrafts[i].id = i + 1;
        aircrafts[i].capacity = rand() % 100 + 50;
        aircrafts[i].current_weight = 0;
        aircrafts[i].num_bags = 0;
    }

    int total_weight = 0;
    int num_bags_loaded = 0;

    for (int i = 0; i < num_bags; ++i) {
        int random_aircraft = rand() % num_aircrafts;

        if (aircrafts[random_aircraft].current_weight + all_bags[i].weight <= aircrafts[random_aircraft].capacity) {
            aircrafts[random_aircraft].bags[aircrafts[random_aircraft].num_bags] = all_bags[i];
            aircrafts[random_aircraft].num_bags++;
            total_weight += all_bags[i].weight;
            num_bags_loaded++;
        }
    }

    printf("\nTotal weight of loaded bags: %d kg\n", total_weight);
    printf("Number of bags loaded: %d\n", num_bags_loaded);

    for (int i = 0; i < num_aircrafts; ++i) {
        print_aircraft(aircrafts[i]);
    }

    return 0;
}