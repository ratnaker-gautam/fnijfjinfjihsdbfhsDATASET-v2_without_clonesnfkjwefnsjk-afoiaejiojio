//GEMINI-pro DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Constants
#define NUM_BAGS 100
#define MAX_FLIGHT_DELAY 60
#define MAX_BAG_DELAY 15
#define MAX_CONVEYOR_DELAY 5

// Data structures
typedef struct {
    int id;
    int flight_number;
    int flight_delay;
    int bag_delay;
    int conveyor_delay;
    int status; // 0 = not checked in, 1 = checked in, 2 = on conveyor, 3 = arrived at destination
} bag;

typedef struct {
    int id;
    int capacity;
    int current_bags;
    int delay;
} conveyor;

// Function declarations
void print_bags(bag bags[], int num_bags);
void print_conveyors(conveyor conveyors[], int num_conveyors);
void check_in_bags(bag bags[], int num_bags);
void generate_flight_delays(bag bags[], int num_bags);
void generate_bag_delays(bag bags[], int num_bags);
void generate_conveyor_delays(conveyor conveyors[], int num_conveyors);
void move_bags_to_conveyors(bag bags[], int num_bags, conveyor conveyors[], int num_conveyors);
void move_bags_through_conveyors(bag bags[], int num_bags, conveyor conveyors[], int num_conveyors);
void print_results(bag bags[], int num_bags);

// Main function
int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create bags
    bag bags[NUM_BAGS];
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].flight_number = rand() % 100;
        bags[i].status = 0;
    }

    // Create conveyors
    conveyor conveyors[5];
    for (int i = 0; i < 5; i++) {
        conveyors[i].id = i;
        conveyors[i].capacity = 20;
        conveyors[i].current_bags = 0;
        conveyors[i].delay = 0;
    }

    // Check in bags
    check_in_bags(bags, NUM_BAGS);

    // Generate flight delays
    generate_flight_delays(bags, NUM_BAGS);

    // Generate bag delays
    generate_bag_delays(bags, NUM_BAGS);

    // Generate conveyor delays
    generate_conveyor_delays(conveyors, 5);

    // Move bags to conveyors
    move_bags_to_conveyors(bags, NUM_BAGS, conveyors, 5);

    // Move bags through conveyors
    move_bags_through_conveyors(bags, NUM_BAGS, conveyors, 5);

    // Print results
    print_results(bags, NUM_BAGS);

    return 0;
}

// Function definitions
void print_bags(bag bags[], int num_bags) {
    printf("Bags:\n");
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: flight number %d, flight delay %d, bag delay %d, conveyor delay %d, status %d\n", bags[i].id, bags[i].flight_number, bags[i].flight_delay, bags[i].bag_delay, bags[i].conveyor_delay, bags[i].status);
    }
}

void print_conveyors(conveyor conveyors[], int num_conveyors) {
    printf("Conveyors:\n");
    for (int i = 0; i < num_conveyors; i++) {
        printf("Conveyor %d: capacity %d, current bags %d, delay %d\n", conveyors[i].id, conveyors[i].capacity, conveyors[i].current_bags, conveyors[i].delay);
    }
}

void check_in_bags(bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].status = 1;
    }
}

void generate_flight_delays(bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].flight_delay = rand() % MAX_FLIGHT_DELAY;
    }
}

void generate_bag_delays(bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].bag_delay = rand() % MAX_BAG_DELAY;
    }
}

void generate_conveyor_delays(conveyor conveyors[], int num_conveyors) {
    for (int i = 0; i < num_conveyors; i++) {
        conveyors[i].delay = rand() % MAX_CONVEYOR_DELAY;
    }
}

void move_bags_to_conveyors(bag bags[], int num_bags, conveyor conveyors[], int num_conveyors) {
    for (int i = 0; i < num_bags; i++) {
        if (bags[i].status == 1) {
            int conveyor_id = rand() % num_conveyors;
            if (conveyors[conveyor_id].current_bags < conveyors[conveyor_id].capacity) {
                bags[i].status = 2;
                conveyors[conveyor_id].current_bags++;
            }
        }
    }
}

void move_bags_through_conveyors(bag bags[], int num_bags, conveyor conveyors[], int num_conveyors) {
    for (int i = 0; i < num_conveyors; i++) {
        if (conveyors[i].current_bags > 0) {
            for (int j = 0; j < num_bags; j++) {
                if (bags[j].status == 2 && bags[j].conveyor_delay == 0) {
                    bags[j].status = 3;
                    conveyors[i].current_bags--;
                }
            }
        }
    }
}

void print_results(bag bags[], int num_bags) {
    printf("Results:\n");
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d: arrived at destination after %d minutes\n", bags[i].id, bags[i].flight_delay + bags[i].bag_delay + bags[i].conveyor_delay);
    }
}