//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 20
#define NUM_ROUNDS 10

typedef struct {
    int id;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
int num_bags = 0;
int num_rounds = 0;

void generate_bag() {
    bags[num_bags].id = rand() % 1000;
    bags[num_bags].destination = rand() % 10;
    num_bags++;
}

void print_bag(Bag bag) {
    printf("Bag %d is destined for carousel %d\n", bag.id, bag.destination);
}

void sort_bags(Bag bags[], int n) {
    for (int i = 0; i < n-1; i++) {
        for (int j = 0; j < n-i-1; j++) {
            if (bags[j].destination > bags[j+1].destination) {
                Bag temp = bags[j];
                bags[j] = bags[j+1];
                bags[j+1] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        generate_bag();
    }

    printf("Round %d:\n", num_rounds);
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }
    sort_bags(bags, num_bags);
    printf("\nBags sorted by destination carousel:\n");
    for (int i = 0; i < num_bags; i++) {
        print_bag(bags[i]);
    }

    return 0;
}