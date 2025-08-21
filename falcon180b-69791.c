//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_TROUBLES 10

typedef struct {
    int id;
    int dest;
    int weight;
    int status;
} Bag;

Bag bags[NUM_BAGS];
int troubles[NUM_TROUBLES];

void init() {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].dest = rand() % 3 + 1;
        bags[i].weight = rand() % 50 + 1;
        bags[i].status = 0;
    }

    for (i = 0; i < NUM_TROUBLES; i++) {
        troubles[i] = rand() % 5 + 1;
    }
}

void print_bag(Bag bag) {
    printf("ID: %d\n", bag.id);
    printf("Dest: %d\n", bag.dest);
    printf("Weight: %d kg\n", bag.weight);
    printf("Status: %s\n", bag.status? "Trouble" : "OK");
}

int main() {
    srand(time(NULL));
    init();

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d:\n", i + 1);
        print_bag(bags[i]);
    }

    int num_troubles = 0;
    while (num_troubles < NUM_TROUBLES) {
        int bag_id = rand() % NUM_BAGS;
        if (bags[bag_id].status == 0) {
            int trouble_type = troubles[num_troubles];
            switch (trouble_type) {
                case 1:
                    printf("Bag %d has been delayed.\n", bag_id + 1);
                    break;
                case 2:
                    printf("Bag %d has been damaged.\n", bag_id + 1);
                    break;
                case 3:
                    printf("Bag %d has been lost.\n", bag_id + 1);
                    break;
                case 4:
                    printf("Bag %d has been stolen.\n", bag_id + 1);
                    break;
                case 5:
                    printf("Bag %d contains prohibited items.\n", bag_id + 1);
                    break;
            }
            bags[bag_id].status = 1;
            num_troubles++;
        }
    }

    return 0;
}