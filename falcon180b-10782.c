//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define MAX_WAIT_TIME 10 // in seconds

typedef struct {
    int id;
    int destination;
    int wait_time; // time in seconds
} Bag;

void generate_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % 10 + 1;
        bags[i].wait_time = rand() % MAX_WAIT_TIME + 1;
    }
}

void sort_bags(Bag bags[]) {
    int i, j;
    for (i = 0; i < NUM_BAGS - 1; i++) {
        for (j = i + 1; j < NUM_BAGS; j++) {
            if (bags[j].wait_time < bags[i].wait_time) {
                Bag temp = bags[i];
                bags[i] = bags[j];
                bags[j] = temp;
            }
        }
    }
}

void print_bags(Bag bags[]) {
    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("%d -> %d (wait time: %d)\n", bags[i].id, bags[i].destination, bags[i].wait_time);
    }
}

int main() {
    Bag bags[NUM_BAGS];
    generate_bags(bags);
    sort_bags(bags);
    print_bags(bags);

    int i;
    for (i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d has been picked up.\n", bags[i].id);
        sleep(bags[i].wait_time);
    }

    return 0;
}