//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 1000
#define NUM_CAROUSELS 10
#define BAG_SIZE 10
#define MIN_WAIT_TIME 1
#define MAX_WAIT_TIME 5

typedef struct {
    int carousel_num;
    int wait_time;
} Bag;

int main() {
    srand(time(NULL));
    Bag bags[NUM_BAGS];
    int carousel_index = 0;
    int num_bags_arrived = 0;
    int num_bags_claimed = 0;

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].carousel_num = rand() % NUM_CAROUSELS;
        bags[i].wait_time = MIN_WAIT_TIME + rand() % (MAX_WAIT_TIME - MIN_WAIT_TIME + 1);
        printf("Bag %d assigned to carousel %d with a wait time of %d seconds.\n", i+1, bags[i].carousel_num+1, bags[i].wait_time);
    }

    while (num_bags_arrived < NUM_BAGS) {
        for (int i = 0; i < NUM_CAROUSELS; i++) {
            if (carousel_index == i) {
                continue;
            }

            if (rand() % 2 == 0) {
                printf("Bag %d arrived at carousel %d.\n", num_bags_arrived+1, i+1);
                bags[num_bags_arrived].carousel_num = i;
                num_bags_arrived++;
            }
        }

        carousel_index = (carousel_index + 1) % NUM_CAROUSELS;
        printf("Carousel %d is now in use.\n", carousel_index+1);

        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].carousel_num == carousel_index) {
                bags[i].wait_time--;
                if (bags[i].wait_time == 0) {
                    printf("Bag %d claimed at carousel %d.\n", i+1, carousel_index+1);
                    num_bags_claimed++;
                }
            }
        }

        if (num_bags_claimed == NUM_BAGS) {
            printf("All bags have been claimed.\n");
            break;
        }
    }

    printf("Simulation complete.\n");

    return 0;
}