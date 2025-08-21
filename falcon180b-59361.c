//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 50

typedef struct {
    int id;
    int destination;
    int carousel;
    int status;
} Bag;

void initialize_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i;
        bags[i].destination = rand() % NUM_CAROUSELS;
        bags[i].carousel = -1;
        bags[i].status = 0;
    }
}

void print_bag(Bag bag) {
    printf("Bag %d: Destination %d, Carousel %d, Status %d\n", bag.id, bag.destination, bag.carousel, bag.status);
}

void move_bag(Bag bags[], int from_carousel, int to_carousel) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel == from_carousel && bags[i].status == 0) {
            bags[i].carousel = to_carousel;
            bags[i].status = 1;
            break;
        }
    }
}

void sort_bags(Bag bags[]) {
    int i, j;
    for (i = 0; i < NUM_BAGS; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[i].destination > bags[j].destination) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

int main() {
    Bag bags[NUM_BAGS];
    initialize_bags(bags);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        int destination_carousel = bags[i].destination;
        while (destination_carousel == -1) {
            destination_carousel = rand() % NUM_CAROUSELS;
        }
        move_bag(bags, i, destination_carousel);
    }

    sort_bags(bags);

    int num_sorted = 0;
    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel!= -1) {
            num_sorted++;
        }
    }

    printf("Number of sorted bags: %d\n", num_sorted);

    return 0;
}