//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define MAX_FLIGHT_DELAY 20

struct Flight {
    char destination[20];
    int delay;
    int num_bags;
    int bags[NUM_BAGS];
};

struct Bag {
    int flight_id;
    int destination_id;
    int time_to_destination;
};

void init_flights(struct Flight *flights) {
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        flights[i].delay = rand() % MAX_FLIGHT_DELAY;
        for (int j = 0; j < NUM_BAGS; j++) {
            flights[i].bags[j] = rand() % NUM_BAGS;
        }
    }
}

void print_flights(struct Flight *flights) {
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        printf("Flight %d to %s delayed by %d minutes with %d bags:\n", i+1, flights[i].destination, flights[i].delay, flights[i].num_bags);
        for (int j = 0; j < flights[i].num_bags; j++) {
            printf("  Bag %d\n", flights[i].bags[j]+1);
        }
    }
}

void init_bags(struct Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].flight_id = rand() % NUM_FLIGHTS;
        bags[i].destination_id = rand() % NUM_FLIGHTS;
        bags[i].time_to_destination = rand() % 60 + 1;
    }
}

void print_bags(struct Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d is on flight %d to %s and will arrive in %d minutes.\n", i+1, bags[i].flight_id+1, bags[i].destination_id+1, bags[i].time_to_destination);
    }
}

int main() {
    srand(time(NULL));

    struct Flight flights[NUM_FLIGHTS];
    init_flights(flights);
    print_flights(flights);

    struct Bag bags[NUM_BAGS];
    init_bags(bags);
    print_bags(bags);

    return 0;
}