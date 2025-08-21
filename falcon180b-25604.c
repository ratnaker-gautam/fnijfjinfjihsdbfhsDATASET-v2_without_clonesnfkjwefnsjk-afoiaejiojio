//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: multi-threaded
#include <stdio.h>
#include <stdlib.h>
#include <pthread.h>

#define NUM_BAGS 100
#define NUM_HANDLERS 5
#define BAG_SIZE 10
#define BAG_WEIGHT_LIMIT 50

typedef struct {
    int id;
    int size;
    int weight;
    char destination[20];
} Bag;

Bag bags[NUM_BAGS];

void *handler(void *arg) {
    int handler_id = *(int *) arg;

    for (int i = 0; i < NUM_BAGS; i++) {
        if (bags[i].destination[0]!= '\0') {
            printf("Bag %d: Handler %d picked it up for delivery to %s\n", i+1, handler_id, bags[i].destination);
            bags[i].destination[0] = '\0';
        }
    }
}

int main() {
    srand(time(NULL));

    for (int i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i+1;
        bags[i].size = rand() % BAG_SIZE + 1;
        bags[i].weight = rand() % BAG_WEIGHT_LIMIT + 1;
        sprintf(bags[i].destination, "Destination %d", rand() % NUM_BAGS + 1);
    }

    pthread_t handlers[NUM_HANDLERS];

    for (int i = 0; i < NUM_HANDLERS; i++) {
        pthread_create(&handlers[i], NULL, handler, (void *) &i);
    }

    for (int i = 0; i < NUM_HANDLERS; i++) {
        pthread_join(handlers[i], NULL);
    }

    return 0;
}