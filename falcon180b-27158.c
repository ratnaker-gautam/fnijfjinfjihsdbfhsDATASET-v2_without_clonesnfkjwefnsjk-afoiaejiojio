//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define BAG_SIZE 50

typedef struct {
    int flight_num;
    int bag_num;
    int weight;
} Bag;

Bag bags[NUM_BAGS];
int flights[NUM_FLIGHTS];
int num_bags[NUM_FLIGHTS];

void generate_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        int flight_num = rand() % NUM_FLIGHTS;
        int bag_num = rand() % (BAG_SIZE + 1);
        int weight = rand() % 101;
        bags[i] = (Bag) {.flight_num = flight_num,.bag_num = bag_num,.weight = weight};
        num_bags[flight_num]++;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Flight %d, Bag %d, Weight %dkg\n", i+1, bags[i].flight_num, bags[i].bag_num, bags[i].weight);
    }
}

void sort_bags(int flight_num) {
    for (int i = 0; i < num_bags[flight_num]; i++) {
        for (int j = i+1; j < num_bags[flight_num]; j++) {
            if (bags[i].weight > bags[j].weight) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    generate_bags();
    print_bags();
    for (int i = 0; i < NUM_FLIGHTS; i++) {
        sort_bags(i);
    }
    return 0;
}