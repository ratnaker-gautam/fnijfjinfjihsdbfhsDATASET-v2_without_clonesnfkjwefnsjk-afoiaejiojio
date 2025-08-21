//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_FLIGHTS 10
#define NUM_CAROUSELS 5

typedef struct {
    int flight_num;
    int carousel_num;
    int dest_city;
} Bag;

void init_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].flight_num = rand() % NUM_FLIGHTS + 1;
        bags[i].carousel_num = rand() % NUM_CAROUSELS + 1;
        bags[i].dest_city = rand() % 100 + 1;
    }
}

void print_bag(Bag bag) {
    printf("Flight %d, Carousel %d, Destination: %d\n", bag.flight_num, bag.carousel_num, bag.dest_city);
}

void sort_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[i].flight_num > bags[j].flight_num) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    init_bags(bags, NUM_BAGS);

    sort_bags(bags, NUM_BAGS);

    for (int i = 0; i < NUM_BAGS; i++) {
        print_bag(bags[i]);
    }

    return 0;
}