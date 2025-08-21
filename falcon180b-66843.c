//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10

typedef struct {
    int destination;
    int status;
} Bag;

Bag bags[NUM_BAGS];
char destinations[NUM_DESTINATIONS][20];

void init() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = rand() % NUM_DESTINATIONS;
        bags[i].status = 0;
    }
}

void print_bag(Bag b) {
    printf("Bag %d is destined for %s and is currently %s\n", b.destination, destinations[b.destination], b.status? "on the conveyor belt" : "in the baggage claim area");
}

int main() {
    srand(time(NULL));
    init();

    int choice;
    while (1) {
        printf("Welcome to the Airport Baggage Handling Simulation!\n");
        printf("1. Move bags onto the conveyor belt\n");
        printf("2. Move bags from the conveyor belt to the baggage claim area\n");
        printf("3. Print status of all bags\n");
        printf("4. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Moving bags onto the conveyor belt...\n");
                int i;
                for (i = 0; i < NUM_BAGS; i++) {
                    if (bags[i].status == 0) {
                        bags[i].status = 1;
                        printf("Bag %d has been placed on the conveyor belt\n", i+1);
                    }
                }
                break;
            case 2:
                printf("Moving bags from the conveyor belt to the baggage claim area...\n");
                int j;
                for (j = 0; j < NUM_BAGS; j++) {
                    if (bags[j].status == 1) {
                        bags[j].status = 2;
                        printf("Bag %d has been moved to the baggage claim area\n", j+1);
                    }
                }
                break;
            case 3:
                printf("Status of all bags:\n");
                int k;
                for (k = 0; k < NUM_BAGS; k++) {
                    print_bag(bags[k]);
                }
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice. Please try again.\n");
        }
    }

    return 0;
}