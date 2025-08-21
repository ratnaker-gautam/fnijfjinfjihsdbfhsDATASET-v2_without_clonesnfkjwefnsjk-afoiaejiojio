//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define MAX_NUM_BAGS_PER_CAROUSEL 20
#define BAG_SIZE_MIN 1
#define BAG_SIZE_MAX 5

typedef struct {
    int size;
    int carousel_num;
    int position;
} Bag;

void init_bags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].size = rand() % (BAG_SIZE_MAX - BAG_SIZE_MIN + 1) + BAG_SIZE_MIN;
        bags[i].carousel_num = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }
}

void print_bags(Bag bags[NUM_BAGS]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d: size %d, carousel %d, position %d\n", i + 1, bags[i].size, bags[i].carousel_num, bags[i].position);
    }
}

void move_bags(Bag bags[NUM_BAGS], int num_steps) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].position = (bags[i].position + num_steps) % MAX_NUM_BAGS_PER_CAROUSEL;
    }
}

int main() {
    srand(time(NULL));

    Bag bags[NUM_BAGS];
    init_bags(bags);

    printf("Initial baggage positions:\n");
    print_bags(bags);

    int num_steps = rand() % 10 + 1;
    move_bags(bags, num_steps);

    printf("\nAfter moving %d steps:\n", num_steps);
    print_bags(bags);

    return 0;
}