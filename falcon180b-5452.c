//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_WORKERS 5

typedef struct {
    int id;
    int destination;
} Bag;

typedef struct {
    int id;
    int current_bag;
} Worker;

Bag bags[NUM_BAGS];
Worker workers[NUM_WORKERS];

void init_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
    }
}

void init_workers() {
    for (int i = 0; i < NUM_WORKERS; i++) {
        workers[i].id = i + 1;
        workers[i].current_bag = -1;
    }
}

void print_bags() {
    for (int i = 0; i < NUM_BAGS; i++) {
        printf("Bag %d going to destination %d\n", bags[i].id, bags[i].destination);
    }
}

void print_workers() {
    for (int i = 0; i < NUM_WORKERS; i++) {
        printf("Worker %d carrying bag %d\n", workers[i].id, workers[i].current_bag);
    }
}

int find_free_worker() {
    for (int i = 0; i < NUM_WORKERS; i++) {
        if (workers[i].current_bag == -1) {
            return i;
        }
    }
    return -1;
}

void assign_bag(int worker_id, int bag_id) {
    workers[worker_id - 1].current_bag = bag_id;
    bags[bag_id - 1].destination = rand() % NUM_DESTINATIONS + 1;
}

void simulate() {
    srand(time(NULL));
    init_bags();
    init_workers();

    int num_bags_handled = 0;

    while (num_bags_handled < NUM_BAGS) {
        int free_worker = find_free_worker();
        if (free_worker == -1) {
            printf("No free worker found\n");
        } else {
            int bag_id = bags[num_bags_handled].id;
            assign_bag(free_worker + 1, bag_id);
            num_bags_handled++;
        }
    }

    print_bags();
    print_workers();
}

int main() {
    simulate();
    return 0;
}