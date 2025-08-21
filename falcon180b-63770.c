//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_WORKERS 20
#define BAG_SIZE 50

enum bag_status {
    ON_CONVEYOR = 0,
    AT_DESTINATION,
    LOST
};

struct bag {
    char *destination;
    int status;
};

struct worker {
    int id;
    int speed;
};

void generate_bags(struct bag bags[]) {
    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].destination = (char *)malloc(20 * sizeof(char));
        sprintf(bags[i].destination, "Destination %d", i % NUM_DESTINATIONS);
        bags[i].status = ON_CONVEYOR;
    }
}

void generate_workers(struct worker workers[]) {
    for (int i = 0; i < NUM_WORKERS; i++) {
        workers[i].id = i + 1;
        workers[i].speed = rand() % 6 + 1;
    }
}

void simulate_baggage_handling(struct bag bags[], struct worker workers[]) {
    srand(time(NULL));
    generate_bags(bags);
    generate_workers(workers);

    int num_lost_bags = 0;

    for (int i = 0; i < NUM_BAGS; i++) {
        int worker_id = rand() % NUM_WORKERS;
        struct worker *worker = &workers[worker_id];

        while (bags[i].status == ON_CONVEYOR) {
            printf("Bag %s is being handled by worker %d...\n", bags[i].destination, worker->id);
            if (worker->speed >= 5) {
                bags[i].status = AT_DESTINATION;
                printf("Bag %s has reached its destination!\n", bags[i].destination);
            } else {
                bags[i].status = LOST;
                num_lost_bags++;
                printf("Bag %s has been lost!\n", bags[i].destination);
                break;
            }
        }
    }

    printf("Total number of lost bags: %d\n", num_lost_bags);
}

int main() {
    struct bag bags[NUM_BAGS];
    struct worker workers[NUM_WORKERS];

    simulate_baggage_handling(bags, workers);

    return 0;
}