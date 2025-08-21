//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BAGGAGE_TYPES 5
#define BAGGAGE_MAX_SIZE 100
#define BAGGAGE_MIN_SIZE 1
#define BAGGAGE_WEIGHT_LIMIT 50
#define BAGGAGE_DELIVERY_TIME_LIMIT 10

typedef struct baggage {
    int type;
    int size;
    int weight;
    int delivery_time;
} baggage;

void generate_baggage(baggage *baggage) {
    baggage->type = rand() % BAGGAGE_TYPES;
    baggage->size = rand() % (BAGGAGE_MAX_SIZE - BAGGAGE_MIN_SIZE + 1) + BAGGAGE_MIN_SIZE;
    baggage->weight = rand() % (BAGGAGE_WEIGHT_LIMIT + 1);
    baggage->delivery_time = rand() % (BAGGAGE_DELIVERY_TIME_LIMIT + 1);
}

void print_baggage(baggage baggage) {
    printf("Type: %d\n", baggage.type);
    printf("Size: %d\n", baggage.size);
    printf("Weight: %d\n", baggage.weight);
    printf("Delivery time: %d\n", baggage.delivery_time);
}

int main() {
    srand(time(NULL));
    baggage baggage_list[BAGGAGE_MAX_SIZE];
    int baggage_count = 0;

    while (baggage_count < BAGGAGE_MAX_SIZE) {
        baggage new_baggage;
        generate_baggage(&new_baggage);
        if (new_baggage.size + new_baggage.weight <= BAGGAGE_WEIGHT_LIMIT) {
            int i;
            for (i = 0; i < baggage_count; i++) {
                if (baggage_list[i].size + baggage_list[i].weight <= BAGGAGE_WEIGHT_LIMIT) {
                    baggage_list[i] = new_baggage;
                    break;
                }
            }
            if (i == baggage_count) {
                baggage_list[baggage_count] = new_baggage;
                baggage_count++;
            }
        }
    }

    int i;
    for (i = 0; i < baggage_count; i++) {
        print_baggage(baggage_list[i]);
    }

    return 0;
}