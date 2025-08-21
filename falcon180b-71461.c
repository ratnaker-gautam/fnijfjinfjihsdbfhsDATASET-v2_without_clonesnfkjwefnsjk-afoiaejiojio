//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_CAROUSELS 5
#define BAG_SIZE 3
#define CAROUSEL_SIZE 20

typedef struct {
    int id;
    int carousel;
    int position;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];
int num_bags_per_carousel[NUM_CAROUSELS];

void init() {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].carousel = rand() % NUM_CAROUSELS;
        bags[i].position = 0;
    }
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
        num_bags_per_carousel[i] = 0;
    }
}

void move_bags() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        if (carousels[i] < BAG_SIZE) {
            for (int j = 0; j < NUM_BAGS; j++) {
                if (bags[j].carousel == i && bags[j].position == 0) {
                    bags[j].position = carousels[i] + 1;
                    carousels[i]++;
                    num_bags_per_carousel[i]++;
                    break;
                }
            }
        } else {
            for (int j = 0; j < NUM_BAGS; j++) {
                if (bags[j].carousel == i && bags[j].position == carousels[i] - 1) {
                    bags[j].position = 0;
                    carousels[i]--;
                    num_bags_per_carousel[i]--;
                    break;
                }
            }
        }
    }
}

void print_bags() {
    for (int i = 0; i < NUM_CAROUSELS; i++) {
        printf("Carousel %d: ", i + 1);
        for (int j = 0; j < BAG_SIZE; j++) {
            int bag_id = (carousels[i] + j) % NUM_BAGS + 1;
            printf("%d ", bag_id);
        }
        printf("\n");
    }
}

int main() {
    init();
    while (1) {
        move_bags();
        print_bags();
        sleep(1);
    }
    return 0;
}