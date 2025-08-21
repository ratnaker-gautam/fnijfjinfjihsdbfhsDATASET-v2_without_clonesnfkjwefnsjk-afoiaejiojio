//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cryptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct baggage {
    int id;
    int destination;
    int status;
} baggage;

void initialize(baggage *baggage, int size) {
    for (int i = 0; i < size; i++) {
        baggage[i].id = i + 1;
        baggage[i].destination = rand() % 10 + 1;
        baggage[i].status = 0;
    }
}

void print_baggage(baggage *baggage, int size) {
    for (int i = 0; i < size; i++) {
        printf("%d -> %d | ", baggage[i].id, baggage[i].destination);
    }
}

int main() {
    int size = 20;
    baggage baggage[size];

    srand(time(NULL));
    initialize(baggage, size);

    printf("Baggage before sorting:\n");
    print_baggage(baggage, size);

    for (int i = 0; i < size; i++) {
        for (int j = i + 1; j < size; j++) {
            if (baggage[i].destination > baggage[j].destination) {
                int temp_id = baggage[i].id;
                int temp_dest = baggage[i].destination;
                baggage[i].id = baggage[j].id;
                baggage[i].destination = baggage[j].destination;
                baggage[j].id = temp_id;
                baggage[j].destination = temp_dest;
            }
        }
    }

    printf("\nBaggage after sorting:\n");
    print_baggage(baggage, size);

    return 0;
}