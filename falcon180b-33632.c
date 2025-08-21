//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 10
#define CAROUSEL_SIZE 20

typedef struct {
    int id;
    int destination_carousel;
    int current_carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS][CAROUSEL_SIZE];

void initialize_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination_carousel = rand() % NUM_CAROUSELS;
        bags[i].current_carousel = -1;
    }
}

void initialize_carousels() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        for (int j = 0; j < CAROUSEL_SIZE; j++) {
            carousels[i][j] = -1;
        }
    }
}

void print_carousel(int carousel_num) {
    for (int i = 0; i < CAROUSEL_SIZE; i++) {
        if (carousels[carousel_num][i]!= -1) {
            printf("%d ", carousels[carousel_num][i]);
        } else {
            printf("- ");
        }
    }
    printf("\n");
}

void move_bag(int bag_id, int from_carousel, int to_carousel) {
    int from_index = -1;
    int to_index = -1;

    for (int i = 0; i < NUM_CAROUSELS; i++) {
        for (int j = 0; j < CAROUSEL_SIZE; j++) {
            if (carousels[i][j] == bag_id) {
                from_index = i;
                to_index = j;
                break;
            }
        }
    }

    carousels[from_index][from_carousel] = -1;
    carousels[to_index][to_carousel] = bag_id;
    bags[bag_id].current_carousel = to_carousel;
}

int main() {
    srand(time(NULL));
    initialize_bags();
    initialize_carousels();

    int num_iterations = 100;

    for (int i = 0; i < num_iterations; i++) {
        int bag_id = rand() % NUM_BAGS;
        int from_carousel = bags[bag_id].current_carousel;
        int to_carousel = rand() % NUM_CAROUSELS;

        if (from_carousel == -1 || to_carousel == -1) {
            continue;
        }

        move_bag(bag_id, from_carousel, to_carousel);

        printf("Bag %d moved from carousel %d to carousel %d\n", bag_id, from_carousel, to_carousel);
        print_carousel(from_carousel);
        print_carousel(to_carousel);
    }

    return 0;
}