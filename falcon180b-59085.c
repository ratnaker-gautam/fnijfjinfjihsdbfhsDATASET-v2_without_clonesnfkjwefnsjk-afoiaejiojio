//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define CAROUSEL_SIZE 20
#define BAG_WEIGHT_LIMIT 50

typedef struct {
    int bag_id;
    int weight;
    int carousel_num;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void generate_bags() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].bag_id = i + 1;
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
    }
}

void display_bags() {
    printf("Bag ID | Weight\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("%d | %d\n", bags[i].bag_id, bags[i].weight);
    }
}

void distribute_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel_num = rand() % NUM_CAROUSELS;
        while (carousels[carousel_num] >= CAROUSEL_SIZE) {
            carousel_num = rand() % NUM_CAROUSELS;
        }
        bags[i].carousel_num = carousel_num;
        carousels[carousel_num]++;
    }
}

void collect_bags() {
    printf("Collecting bags...\n");
    for (int i = 0; i < NUM_BAGS; i++) {
        int carousel_num = bags[i].carousel_num;
        carousels[carousel_num]--;
        printf("Collected bag %d from carousel %d\n", bags[i].bag_id, carousel_num);
    }
}

int main() {
    generate_bags();
    distribute_bags();
    collect_bags();
    return 0;
}