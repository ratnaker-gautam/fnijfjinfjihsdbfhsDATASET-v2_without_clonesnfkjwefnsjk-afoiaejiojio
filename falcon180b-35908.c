//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WAIT_TIME 10

struct bag {
    int id;
    int weight;
    int destination;
    int wait_time;
    int status; // 0 = in transit, 1 = at destination
};

void generate_bags(struct bag bags[]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].weight = rand() % 50 + 1;
        bags[i].destination = rand() % 10 + 1;
        bags[i].wait_time = rand() % MAX_WAIT_TIME + 1;
        bags[i].status = 0;
    }
}

void print_bag(struct bag bag) {
    printf("ID: %d, Weight: %dkg, Destination: %d, Wait time: %d minutes\n", bag.id, bag.weight, bag.destination, bag.wait_time);
}

int main() {
    struct bag bags[NUM_BAGS];
    generate_bags(bags);

    int current_time = 0;
    while (current_time < MAX_WAIT_TIME * NUM_BAGS) {
        printf("\nCurrent time: %d minutes\n", current_time);
        for (int i = 0; i < NUM_BAGS; i++) {
            if (bags[i].status == 0) {
                bags[i].wait_time--;
                if (bags[i].wait_time == 0) {
                    printf("Bag %d is ready for transport\n", bags[i].id);
                    bags[i].status = 1;
                }
            } else if (bags[i].status == 1) {
                printf("Bag %d is in transit\n", bags[i].id);
            }
        }
        current_time++;
        sleep(1);
    }

    return 0;
}