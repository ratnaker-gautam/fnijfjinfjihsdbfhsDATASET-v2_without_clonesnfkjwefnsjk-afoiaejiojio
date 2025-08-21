//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 100
#define MAX_PLANES 10
#define MAX_BAGGAGES 50

typedef struct {
    int id;
    int plane_id;
    int destination;
} Baggage;

Baggage baggage[MAX_BAGS];

void generate_baggage() {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        baggage[i].id = i + 1;
        baggage[i].plane_id = rand() % MAX_PLANES + 1;
        baggage[i].destination = rand() % 3;
    }
}

void print_baggage(int id) {
    int i;
    for (i = 0; i < MAX_BAGS; i++) {
        if (baggage[i].id == id) {
            printf("Baggage ID: %d\n", baggage[i].id);
            printf("Plane ID: %d\n", baggage[i].plane_id);
            printf("Destination: %d\n", baggage[i].destination);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    generate_baggage();

    int choice, id;
    while (1) {
        printf("1. Print Baggage Information\n");
        printf("2. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            printf("Enter Baggage ID: ");
            scanf("%d", &id);
            print_baggage(id);
            break;

        case 2:
            exit(0);

        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}