//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define BAG_WEIGHT_LIMIT 50
#define BAG_VALUE_LIMIT 1000
#define DELAY_MIN 1
#define DELAY_MAX 5

typedef struct {
    int id;
    int weight;
    int value;
} Bag;

Bag bags[NUM_BAGS];
int carousel_status[NUM_CAROUSELS];

void generate_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
        bags[i].value = rand() % BAG_VALUE_LIMIT + 1;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: Weight %d, Value %d\n", bags[i].id, bags[i].weight, bags[i].value);
    }
}

int get_empty_carousel() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        if (carousel_status[i] == 0) {
            return i;
        }
    }
    return -1;
}

void place_bag_on_carousel(int carousel_num, Bag bag) {
    carousel_status[carousel_num] = 1;
    printf("Bag %d placed on carousel %d\n", bag.id, carousel_num + 1);
}

void remove_bag_from_carousel(int carousel_num) {
    carousel_status[carousel_num] = 0;
    printf("Bag removed from carousel %d\n", carousel_num + 1);
}

int main() {
    generate_bags();
    print_bags();

    int num_bags_placed = 0;
    while (num_bags_placed < NUM_BAGS) {
        int carousel_num = get_empty_carousel();
        if (carousel_num!= -1) {
            Bag bag = bags[num_bags_placed];
            place_bag_on_carousel(carousel_num, bag);
            num_bags_placed++;
        } else {
            int delay = rand() % (DELAY_MAX - DELAY_MIN + 1) + DELAY_MIN;
            printf("No empty carousel available. Waiting for %d seconds...\n", delay);
            sleep(delay);
        }
    }

    return 0;
}