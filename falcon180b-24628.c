//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <pthread.h>

#define NUM_BAGS 100
#define MAX_SIZE 10
#define NUM_CONVEYORS 3
#define SLEEP_TIME 1

typedef struct {
    int id;
    int size;
    int destination;
} Bag;

Bag bags[NUM_BAGS];
pthread_t threads[NUM_BAGS];

void *bag_handler(void *arg) {
    int i = *(int *) arg;

    printf("Bag %d has been loaded onto conveyor belt.\n", i);
    sleep(SLEEP_TIME);

    int j;
    for (j = 0; j < NUM_CONVEYORS; j++) {
        if (bags[i].destination == j) {
            printf("Bag %d has reached its destination at conveyor belt %d.\n", i, j);
            break;
        }
    }

    pthread_exit(0);
}

int main() {
    int i, j;

    srand(time(NULL));

    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].size = rand() % MAX_SIZE + 1;
        bags[i].destination = rand() % NUM_CONVEYORS;

        printf("Bag %d has been checked in with a size of %d and a destination of conveyor belt %d.\n",
               i + 1, bags[i].size, bags[i].destination);

        pthread_create(&threads[i], NULL, bag_handler, &i);
    }

    for (i = 0; i < NUM_BAGS; i++) {
        pthread_join(threads[i], NULL);
    }

    return 0;
}