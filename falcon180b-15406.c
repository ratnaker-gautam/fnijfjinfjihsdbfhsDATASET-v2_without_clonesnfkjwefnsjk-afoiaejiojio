//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define BAG_SIZE 50 // Maximum size of a bag in kg

// Structure for a baggage
typedef struct {
    int id; // Baggage ID
    int destination; // Destination airport code
    int size; // Size of the baggage in kg
} Baggage;

// Function to generate random baggage data
void generate_baggage(Baggage* baggage, int num_bags) {
    srand(time(NULL));
    for (int i = 0; i < num_bags; i++) {
        baggage[i].id = i + 1;
        baggage[i].destination = rand() % NUM_DESTINATIONS + 1;
        baggage[i].size = rand() % BAG_SIZE + 1;
    }
}

// Function to sort the baggage based on their destination
void sort_baggage(Baggage* baggage, int num_bags) {
    for (int i = 0; i < num_bags - 1; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (baggage[i].destination > baggage[j].destination) {
                Baggage temp = baggage[i];
                baggage[i] = baggage[j];
                baggage[j] = temp;
            }
        }
    }
}

// Function to print the baggage details
void print_baggage(Baggage* baggage, int num_bags) {
    printf("Baggage ID | Destination | Size\n");
    for (int i = 0; i < num_bags; i++) {
        printf("%d | %d | %d kg\n", baggage[i].id, baggage[i].destination, baggage[i].size);
    }
}

// Function to load the baggage onto the plane
void load_baggage(Baggage* baggage, int num_bags, int plane_capacity) {
    int loaded_bags = 0;
    for (int i = 0; i < num_bags; i++) {
        if (loaded_bags < plane_capacity) {
            loaded_bags++;
        } else {
            break;
        }
    }
}

int main() {
    Baggage baggage[NUM_BAGS];
    generate_baggage(baggage, NUM_BAGS);
    sort_baggage(baggage, NUM_BAGS);
    print_baggage(baggage, NUM_BAGS);
    load_baggage(baggage, NUM_BAGS, 200); // Plane capacity is 200 kg
    return 0;
}