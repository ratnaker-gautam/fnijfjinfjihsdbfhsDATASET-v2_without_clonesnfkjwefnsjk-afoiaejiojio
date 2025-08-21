//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 4
#define BAG_SIZE 50

typedef struct {
    int id;
    int carousel;
    int status;
} Bag;

void init_bags(Bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].status = 0;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d, Carousel %d, Status %d\n", bag.id, bag.carousel, bag.status);
}

void move_bag(Bag bags[], int from_carousel, int to_carousel) {
    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == from_carousel && bags[i].status == 0) {
            bags[i].carousel = to_carousel;
            bags[i].status = 1;
            printf("Bag %d moved from Carousel %d to Carousel %d\n", i, from_carousel, to_carousel);
            break;
        }
    }
}

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    init_bags(bags);

    int num_moves = 0;
    while (num_moves < NUM_BAGS) {
        int from_carousel = rand() % NUM_CAROUSELS;
        int to_carousel = rand() % NUM_CAROUSELS;

        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].carousel == from_carousel && bags[i].status == 0) {
                move_bag(bags, from_carousel, to_carousel);
                num_moves++;
                break;
            }
        }

        printf("Current bag locations:\n");
        for (int i = 0; i < NUM_BAGS; i++) {
            print_bag(bags[i]);
        }
    }

    return 0;
}