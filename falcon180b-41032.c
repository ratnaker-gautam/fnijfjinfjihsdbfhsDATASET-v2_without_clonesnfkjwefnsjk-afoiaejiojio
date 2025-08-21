//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 10
#define NUM_DESTINATIONS 20

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int carousel_bags[NUM_CAROUSELS][10];
int destination_bags[NUM_DESTINATIONS][10];

void generate_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void distribute_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel = rand() % NUM_CAROUSELS;
        int j;
        for (j = 0; j < 10 && carousel_bags[carousel][j]!= 0; j++) {
            ;
        }
        carousel_bags[carousel][j] = bags[i].id;
    }
}

void sort_bags_by_destination() {
    for (int i = 0; i < NUM_DESTINATIONS; i++) {
        int count = 0;
        for (int j = 0; j < NUM_BAGS; j++) {
            if (bags[j].destination == i + 1) {
                destination_bags[i][count++] = j;
            }
        }
    }
}

void print_bags_at_destination(int dest) {
    printf("Bags at destination %d:\n", dest);
    for (int i = 0; i < 10 && destination_bags[dest][i]!= 0; i++) {
        printf("%d ", destination_bags[dest][i]);
    }
    printf("\n");
}

int main() {
    generate_bags();
    distribute_bags();
    sort_bags_by_destination();

    int choice;
    while (1) {
        printf("1. Print bags by destination\n");
        printf("2. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter the destination number: ");
                scanf("%d", &choice);
                print_bags_at_destination(choice - 1);
                break;
            case 2:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}