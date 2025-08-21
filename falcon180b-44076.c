//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <stdbool.h>

#define NUM_BAGS 1000
#define NUM_CONVEYORS 5
#define NUM_CAROUSELS 3
#define NUM_DESTINATIONS 10
#define BAG_SIZE 10

typedef struct {
    int id;
    char destination;
    bool is_checked;
} Bag;

Bag bags[NUM_BAGS];

void generate_bags(void) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + rand() % NUM_DESTINATIONS;
        bags[i].is_checked = false;
    }
}

void print_bag(Bag bag) {
    printf("Bag ID: %d\n", bag.id);
    printf("Destination: %c\n", bag.destination);
    printf("Checked: %s\n", bag.is_checked? "Yes" : "No");
}

void sort_bags_by_destination(int conveyor_index) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == 'A' + conveyor_index) {
            Bag temp = bags[i];
            bags[i] = bags[conveyor_index];
            bags[conveyor_index] = temp;
            conveyor_index++;
        }
    }
}

void load_bags_onto_conveyor(int conveyor_index) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == 'A' + conveyor_index) {
            printf("Loading Bag ID %d onto Conveyor %d\n", bags[i].id, conveyor_index + 1);
        }
    }
}

void unload_bags_from_conveyor(int conveyor_index) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == 'A' + conveyor_index) {
            printf("Unloading Bag ID %d from Conveyor %d\n", bags[i].id, conveyor_index + 1);
        }
    }
}

void distribute_bags_to_carousels(int carousel_index) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == 'A' + carousel_index) {
            printf("Distributing Bag ID %d to Carousel %d\n", bags[i].id, carousel_index + 1);
        }
    }
}

void check_bags(int carousel_index) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination == 'A' + carousel_index) {
            bags[i].is_checked = true;
        }
    }
}

void main() {
    srand(time(NULL));
    generate_bags();

    printf("Starting baggage handling system...\n");

    for (int i = 0; i < NUM_CONVEYORS; i++) {
        sort_bags_by_destination(i);
        load_bags_onto_conveyor(i);
        unload_bags_from_conveyor(i);
    }

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        distribute_bags_to_carousels(i);
        check_bags(i);
    }

    printf("Baggage handling system complete.\n");
}