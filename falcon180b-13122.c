//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shape shifting
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_BAGS 1000

typedef struct {
    int id;
    int destination;
    int status;
} Bag;

Bag bags[MAX_BAGS];
int num_bags = 0;

void init() {
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = rand() % 4;
        bags[i].status = 0;
    }
}

void print_bag(Bag b) {
    printf("Bag %d: destination %d, status %d\n", b.id, b.destination, b.status);
}

void sort_bags() {
    for (int i = 0; i < num_bags; i++) {
        int j = i;
        while (j > 0 && bags[j - 1].destination > bags[j].destination) {
            Bag temp = bags[j];
            bags[j] = bags[j - 1];
            bags[j - 1] = temp;
            j--;
        }
    }
}

void handle_bag(Bag b) {
    if (b.destination == 0) {
        printf("Bag %d has arrived at its destination.\n", b.id);
    } else {
        printf("Bag %d is being transferred to conveyor belt %d.\n", b.id, b.destination);
    }
}

int main() {
    srand(time(NULL));
    init();

    while (1) {
        for (int i = 0; i < num_bags; i++) {
            handle_bag(bags[i]);
        }
        sort_bags();
        printf("\n");
    }

    return 0;
}