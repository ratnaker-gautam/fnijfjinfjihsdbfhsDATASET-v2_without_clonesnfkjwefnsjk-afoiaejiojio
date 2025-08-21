//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 50
#define CAROUSEL_SIZE 500

typedef struct {
    int id;
    int destination;
    int carousel;
} Bag;

Bag bags[NUM_BAGS];
int carousels[NUM_CAROUSELS];

void init() {
    int i, j;
    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_CAROUSELS + 1;
        bags[i].carousel = -1;
    }

    for (i = 0; i < NUM_CAROUSELS; i++) {
        carousels[i] = 0;
    }
}

void print_bags() {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].carousel!= -1) {
            printf("Bag %d on carousel %d going to %d\n", bags[i].id, bags[i].carousel, bags[i].destination);
        } else {
            printf("Bag %d not on any carousel\n", bags[i].id);
        }
    }
}

void move_bag(int bag_id, int from_carousel, int to_carousel) {
    int i;

    for (i = 0; i < NUM_BAGS; i++) {
        if (bags[i].id == bag_id) {
            bags[i].carousel = to_carousel;
            break;
        }
    }

    carousels[to_carousel]++;
    carousels[from_carousel]--;
}

int main() {
    int i, j;

    init();

    while (1) {
        system("clear");
        print_bags();

        for (i = 0; i < NUM_BAGS; i++) {
            if (bags[i].carousel == -1) {
                for (j = 0; j < NUM_CAROUSELS; j++) {
                    if (carousels[j] < CAROUSEL_SIZE) {
                        move_bag(i + 1, -1, j + 1);
                        break;
                    }
                }
            }
        }

        sleep(1);
    }

    return 0;
}