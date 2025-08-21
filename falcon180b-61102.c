//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define MAX_BAGS_PER_CAROUSEL 20

typedef struct {
    int carousel_num;
    int bag_index;
} Bag;

void initialize_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        bags[i].carousel_num = rand() % NUM_CAROUSELS;
        bags[i].bag_index = i;
    }
}

void print_bags(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        printf("Bag %d is on carousel %d\n", bags[i].bag_index, bags[i].carousel_num);
    }
}

void sort_bags_by_carousel(Bag bags[], int num_bags) {
    for (int i = 0; i < num_bags; i++) {
        for (int j = i + 1; j < num_bags; j++) {
            if (bags[i].carousel_num > bags[j].carousel_num) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void move_bags_to_carousels(Bag bags[], int num_bags, int num_carousels) {
    for (int i = 0; i < num_bags; i++) {
        int carousel_num = bags[i].carousel_num;
        int bag_index = bags[i].bag_index;
        if (carousel_num >= num_carousels) {
            carousel_num %= num_carousels;
        }
        printf("Moving bag %d to carousel %d\n", bag_index, carousel_num);
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    initialize_bags(bags, NUM_BAGS);
    print_bags(bags, NUM_BAGS);
    sort_bags_by_carousel(bags, NUM_BAGS);
    move_bags_to_carousels(bags, NUM_BAGS, NUM_CAROUSELS);
    return 0;
}