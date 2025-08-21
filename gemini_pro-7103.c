//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <assert.h>

// Constants
#define NUM_BAGS 100
#define NUM_CHECKIN_DESKS 5
#define NUM_BAGGAGE_CLAIM_CONVEYORS 5
#define MAX_WAIT_TIME 10  // in minutes

// Data structures
typedef struct Bag {
    int id;
    int checkin_desk;
    int baggage_claim_conveyor;
    double arrival_time;
    double checkin_time;
    double departure_time;
} Bag;

typedef struct Queue {
    Bag *bags;
    int head;
    int tail;
    int size;
} Queue;

// Function declarations
void create_bags(Bag *bags);
void create_queues(Queue *checkin_desks, Queue *baggage_claim_conveyors);
void simulate_airport(Bag *bags, Queue *checkin_desks, Queue *baggage_claim_conveyors);
void print_results(Bag *bags);
bool is_empty(Queue *queue);
void enqueue(Queue *queue, Bag *bag);
Bag *dequeue(Queue *queue);
int get_random_number(int min, int max);

// Main function
int main() {
    // Initialize random seed
    srand(time(NULL));

    // Create bags
    Bag bags[NUM_BAGS];
    create_bags(bags);

    // Create queues
    Queue checkin_desks[NUM_CHECKIN_DESKS];
    Queue baggage_claim_conveyors[NUM_BAGGAGE_CLAIM_CONVEYORS];
    create_queues(checkin_desks, baggage_claim_conveyors);

    // Simulate airport
    simulate_airport(bags, checkin_desks, baggage_claim_conveyors);

    // Print results
    print_results(bags);

    return 0;
}

// Function definitions
void create_bags(Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].checkin_desk = get_random_number(1, NUM_CHECKIN_DESKS);
        bags[i].baggage_claim_conveyor = get_random_number(1, NUM_BAGGAGE_CLAIM_CONVEYORS);
        bags[i].arrival_time = get_random_number(0, MAX_WAIT_TIME);
    }
}

void create_queues(Queue *checkin_desks, Queue *baggage_claim_conveyors) {
    for (int i = 0; i < NUM_CHECKIN_DESKS; i++) {
        checkin_desks[i].bags = malloc(sizeof(Bag) * NUM_BAGS);
        checkin_desks[i].head = 0;
        checkin_desks[i].tail = 0;
        checkin_desks[i].size = 0;
    }

    for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
        baggage_claim_conveyors[i].bags = malloc(sizeof(Bag) * NUM_BAGS);
        baggage_claim_conveyors[i].head = 0;
        baggage_claim_conveyors[i].tail = 0;
        baggage_claim_conveyors[i].size = 0;
    }
}

void simulate_airport(Bag *bags, Queue *checkin_desks, Queue *baggage_claim_conveyors) {
    for (int i = 0; i < NUM_BAGS; i++) {
        // Check if the first passenger has arrived
        if (bags[i].arrival_time == 0) {
            // Enqueue the passenger into the checkin desk
            enqueue(&checkin_desks[bags[i].checkin_desk - 1], &bags[i]);
        }
    }

    for (int i = 0; i < NUM_CHECKIN_DESKS; i++) {
        while (!is_empty(&checkin_desks[i])) {
            // Dequeue the next passenger from the checkin desk
            Bag *bag = dequeue(&checkin_desks[i]);

            // Update the bag's checkin time
            bag->checkin_time = bag->arrival_time;

            // Enqueue the bag into the baggage claim conveyor
            enqueue(&baggage_claim_conveyors[bag->baggage_claim_conveyor - 1], bag);
        }
    }

    for (int i = 0; i < NUM_BAGGAGE_CLAIM_CONVEYORS; i++) {
        while (!is_empty(&baggage_claim_conveyors[i])) {
            // Dequeue the next bag from the baggage claim conveyor
            Bag *bag = dequeue(&baggage_claim_conveyors[i]);

            // Update the bag's departure time
            bag->departure_time = bag->checkin_time;
        }
    }
}

void print_results(Bag *bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d\n", bags[i].id);
        printf("Checkin desk: %d\n", bags[i].checkin_desk);
        printf("Baggage claim conveyor: %d\n", bags[i].baggage_claim_conveyor);
        printf("Arrival time: %.2f minutes\n", bags[i].arrival_time);
        printf("Checkin time: %.2f minutes\n", bags[i].checkin_time);
        printf("Departure time: %.2f minutes\n\n", bags[i].departure_time);
    }
}

bool is_empty(Queue *queue) {
    return queue->size == 0;
}

void enqueue(Queue *queue, Bag *bag) {
    queue->bags[queue->tail] = *bag;
    queue->tail = (queue->tail + 1) % NUM_BAGS;
    queue->size++;

    assert(queue->size <= NUM_BAGS);
}

Bag *dequeue(Queue *queue) {
    Bag *bag = &queue->bags[queue->head];
    queue->head = (queue->head + 1) % NUM_BAGS;
    queue->size--;

    assert(queue->size >= 0);

    return bag;
}

int get_random_number(int min, int max) {
    return rand() % (max - min + 1) + min;
}