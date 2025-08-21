//Falcon2-11B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#define MAX_BAGS 100
#define MAX_HANDLERS 10
#define MAX_CHECKPOINTS 3
int main() {
    int bags[MAX_BAGS];
    int handlers[MAX_HANDLERS];
    int checkpoints[MAX_CHECKPOINTS];
    int num_bags = 0;
    int num_handlers = 0;
    int num_checkpoints = 0;
    int num_handlers_at_checkpoint = 0;
    int current_bag = 0;
    int current_handler = 0;
    int current_checkpoint = 0;
    srand(time(NULL));
    for (int i = 0; i < MAX_BAGS; i++) {
        bags[i] = rand() % 1000 + 1;
        num_bags++;
    }
    for (int i = 0; i < MAX_HANDLERS; i++) {
        handlers[i] = rand() % 1000 + 1;
        num_handlers++;
    }
    for (int i = 0; i < MAX_CHECKPOINTS; i++) {
        checkpoints[i] = rand() % 1000 + 1;
        num_checkpoints++;
    }
    printf("Number of bags: %d\n", num_bags);
    printf("Number of handlers: %d\n", num_handlers);
    printf("Number of checkpoints: %d\n", num_checkpoints);
    while (num_bags > 0) {
        int random_bag = rand() % num_bags;
        int random_handler = rand() % num_handlers;
        int random_checkpoint = rand() % num_checkpoints;
        if (random_bag!= current_bag && random_handler!= current_handler && random_checkpoint!= current_checkpoint) {
            bags[random_bag]--;
            handlers[random_handler]--;
            checkpoints[random_checkpoint]--;
            current_bag = random_bag;
            current_handler = random_handler;
            current_checkpoint = random_checkpoint;
            printf("Baggage handled: %d, %d, %d\n", bags[random_bag], handlers[random_handler], checkpoints[random_checkpoint]);
            num_bags--;
            num_handlers--;
            num_checkpoints--;
        } else {
            printf("Duplicate bag, handler, or checkpoint detected\n");
        }
    }
    printf("Baggage handling simulation complete\n");
    return 0;
}