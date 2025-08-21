//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int id;
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int destinations[NUM_DESTINATIONS];
int num_destinations = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }
}

void print_bag(Bag b) {
    printf("Bag %d -> Destination: %d | Status: %d\n", b.id, b.destination, b.status);
}

void print_destinations() {
    for (int i = 0; i < num_destinations; i++) {
        printf("%d ", destinations[i]);
    }
    printf("\n");
}

int main() {
    init();
    int choice;
    while (1) {
        printf("1. Add Bag\n");
        printf("2. Remove Bag\n");
        printf("3. Print Destinations\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);
        switch (choice) {
        case 1:
            printf("Enter the Bag ID: ");
            int id = scanf("%d", &bags[NUM_BAGS - 1].id);
            bags[NUM_BAGS - 1].destination = rand() % NUM_DESTINATIONS;
            bags[NUM_BAGS - 1].status = 0;
            num_destinations++;
            break;
        case 2:
            printf("Enter the Bag ID: ");
            int remove_id = scanf("%d", &bags[NUM_BAGS - 1].id);
            for (int i = 0; i < NUM_BAGS; i++) {
                if (bags[i].id == remove_id) {
                    bags[i].status = 1;
                    printf("Bag %d removed.\n", remove_id);
                }
            }
            break;
        case 3:
            print_destinations();
            break;
        case 4:
            exit(0);
        default:
            printf("Invalid choice.\n");
        }
    }
    return 0;
}