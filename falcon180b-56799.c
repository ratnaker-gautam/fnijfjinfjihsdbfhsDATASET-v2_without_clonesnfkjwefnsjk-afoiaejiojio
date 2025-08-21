//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000
#define MAX_FLIGHTS 100
#define MAX_BAG_TYPES 10
#define MAX_DESTINATIONS 50
#define MAX_BAG_SIZE 50

typedef struct {
    int flight_id;
    int destination;
    int bag_type;
    int size;
} Bag;

Bag bags[MAX_BAGS];

void generate_bags() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        bags[i].flight_id = rand() % MAX_FLIGHTS;
        bags[i].destination = rand() % MAX_DESTINATIONS;
        bags[i].bag_type = rand() % MAX_BAG_TYPES;
        bags[i].size = rand() % MAX_BAG_SIZE;
    }
}

void print_bag(Bag bag) {
    printf("Flight ID: %d\n", bag.flight_id);
    printf("Destination: %d\n", bag.destination);
    printf("Bag Type: %d\n", bag.bag_type);
    printf("Size: %d\n", bag.size);
}

int main() {
    srand(time(NULL));
    generate_bags();

    int choice;
    while (1) {
        printf("1. Print a random bag\n");
        printf("2. Print all bags\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                int bag_id = rand() % MAX_BAGS;
                print_bag(bags[bag_id]);
                break;
            case 2:
                printf("All Bags:\n");
                int i;
                for (i = 0; i < MAX_BAGS; i++) {
                    print_bag(bags[i]);
                }
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}