//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define BAG_SIZE 50

// Baggage structure
typedef struct {
    int id;
    int weight;
    int priority;
    int status;
} Baggage;

// Function prototypes
void generate_bags(Baggage* bags);
void sort_bags(Baggage* bags);
void print_bags(Baggage* bags);
void process_bag(Baggage* bag);

int main(void) {
    srand(time(NULL)); // Seed the random number generator with current time

    Baggage bags[NUM_BAGS];
    generate_bags(bags); // Generate random bags
    sort_bags(bags); // Sort bags by weight and priority
    print_bags(bags); // Print the initial state of bags

    return 0;
}

// Generate random bags
void generate_bags(Baggage* bags) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1; // Bag ID starts from 1
        bags[i].weight = rand() % BAG_SIZE + 1; // Random weight between 1 and 50 kg
        bags[i].priority = rand() % 3; // Random priority between 0 and 2
        bags[i].status = 0; // Initial status is unprocessed
    }
}

// Sort bags by weight and priority
void sort_bags(Baggage* bags) {
    for (int i = 0; i < NUM_BAGS - 1; i++) {
        for (int j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].weight > bags[j].weight) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            } else if (bags[i].weight == bags[j].weight && bags[i].priority > bags[j].priority) {
                Baggage temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

// Print the current state of bags
void print_bags(Baggage* bags) {
    printf("Bag ID | Weight (kg) | Priority | Status\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d | %d | %d | %d\n", bags[i].id, bags[i].weight, bags[i].priority, bags[i].status);
    }
}

// Process a bag
void process_bag(Baggage* bag) {
    int conveyor_belt_capacity = 500; // Conveyor belt capacity in kg
    int current_weight_on_belt = 0; // Current weight on the conveyor belt

    if (bag->weight <= conveyor_belt_capacity - current_weight_on_belt) {
        // Bag can be placed on the conveyor belt
        bag->status = 1; // Mark as processed
        current_weight_on_belt += bag->weight;
        printf("Bag %d placed on the conveyor belt.\n", bag->id);
    } else {
        // Bag cannot be placed on the conveyor belt
        bag->status = 2; // Mark as rejected
        printf("Bag %d rejected due to overweight.\n", bag->id);
    }
}