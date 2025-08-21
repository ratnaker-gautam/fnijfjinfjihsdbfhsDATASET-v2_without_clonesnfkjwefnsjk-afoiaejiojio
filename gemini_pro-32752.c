//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <assert.h>

#define MAX_BAGS 100
#define MAX_FLIGHTS 10
#define MAX_CONVEYORS 5

typedef struct {
    int id;
    int weight;
    int flight_id;
} bag;

typedef struct {
    int id;
    int source_conveyor;
    int destination_conveyor;
    int speed;
} conveyor;

typedef struct {
    int id;
    int arrival_time;
    int departure_time;
    int bags_count;
    bag* bags;
} flight;

typedef struct {
    int id;
    int bags_count;
    bag* bags;
} conveyor_buffer;

void print_bag(bag* b) {
    printf("Bag %d: weight = %d, flight_id = %d\n", b->id, b->weight, b->flight_id);
}

void print_conveyor(conveyor* c) {
    printf("Conveyor %d: source_conveyor = %d, destination_conveyor = %d, speed = %d\n", c->id, c->source_conveyor, c->destination_conveyor, c->speed);
}

void print_flight(flight* f) {
    printf("Flight %d: arrival_time = %d, departure_time = %d, bags_count = %d\n", f->id, f->arrival_time, f->departure_time, f->bags_count);
    for (int i = 0; i < f->bags_count; i++) {
        print_bag(&f->bags[i]);
    }
}

void print_conveyor_buffer(conveyor_buffer* cb) {
    printf("Conveyor Buffer %d: bags_count = %d\n", cb->id, cb->bags_count);
    for (int i = 0; i < cb->bags_count; i++) {
        print_bag(&cb->bags[i]);
    }
}

int main() {
    srand(time(NULL));

    // Generate random bags
    bag bags[MAX_BAGS];
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].weight = rand() % 100;
        bags[i].flight_id = rand() % MAX_FLIGHTS;
    }

    // Generate random conveyors
    conveyor conveyors[MAX_CONVEYORS];
    for (int i = 0; i < MAX_CONVEYORS; i++) {
        conveyors[i].id = i;
        conveyors[i].source_conveyor = rand() % MAX_CONVEYORS;
        conveyors[i].destination_conveyor = rand() % MAX_CONVEYORS;
        conveyors[i].speed = rand() % 100;
    }

    // Generate random flights
    flight flights[MAX_FLIGHTS];
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        flights[i].id = i;
        flights[i].arrival_time = rand() % 1000;
        flights[i].departure_time = rand() % 1000;
        flights[i].bags_count = rand() % MAX_BAGS;
        flights[i].bags = malloc(sizeof(bag) * flights[i].bags_count);
        for (int j = 0; j < flights[i].bags_count; j++) {
            flights[i].bags[j] = bags[rand() % MAX_BAGS];
        }
    }

    // Generate random conveyor buffers
    conveyor_buffer conveyor_buffers[MAX_CONVEYORS];
    for (int i = 0; i < MAX_CONVEYORS; i++) {
        conveyor_buffers[i].id = i;
        conveyor_buffers[i].bags_count = rand() % MAX_BAGS;
        conveyor_buffers[i].bags = malloc(sizeof(bag) * conveyor_buffers[i].bags_count);
        for (int j = 0; j < conveyor_buffers[i].bags_count; j++) {
            conveyor_buffers[i].bags[j] = bags[rand() % MAX_BAGS];
        }
    }

    // Print the generated data
    printf("Bags:\n");
    for (int i = 0; i < MAX_BAGS; i++) {
        print_bag(&bags[i]);
    }

    printf("\nConveyors:\n");
    for (int i = 0; i < MAX_CONVEYORS; i++) {
        print_conveyor(&conveyors[i]);
    }

    printf("\nFlights:\n");
    for (int i = 0; i < MAX_FLIGHTS; i++) {
        print_flight(&flights[i]);
    }

    printf("\nConveyor Buffers:\n");
    for (int i = 0; i < MAX_CONVEYORS; i++) {
        print_conveyor_buffer(&conveyor_buffers[i]);
    }

    return 0;
}