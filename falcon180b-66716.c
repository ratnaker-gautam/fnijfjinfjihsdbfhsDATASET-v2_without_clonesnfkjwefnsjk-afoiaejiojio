//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5

typedef struct {
    int id;
    char destination;
    int carousel;
} Bag;

void init_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = 'A' + (i % 5);
        bags[i].carousel = i % NUM_CAROUSELS;
    }
}

void print_bag(const Bag *bag) {
    printf("Bag %d: Destination %c, Carousel %d\n", bag->id, bag->destination, bag->carousel);
}

void move_bag(Bag bags[], int from_carousel, int to_carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == from_carousel && bags[i].destination == 'A') {
            bags[i].carousel = to_carousel;
            printf("Moved bag %d from carousel %d to carousel %d\n", bags[i].id, from_carousel, to_carousel);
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

        move_bag(bags, from_carousel, to_carousel);
        num_moves++;

        sleep(1);
    }

    return 0;
}