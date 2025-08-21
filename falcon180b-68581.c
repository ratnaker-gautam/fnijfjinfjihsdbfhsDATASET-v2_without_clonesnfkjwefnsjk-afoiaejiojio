//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGS 100
#define NUM_DESTINATIONS 10
#define NUM_HANDLERS 5

typedef struct {
    int id;
    int destination;
    int handler;
} Bag;

Bag bags[NUM_BAGS];
int handler_counts[NUM_HANDLERS];

void initialize() {
    int i, j;
    srand(time(NULL));
    for (i = 0; i < NUM_BAGS; i++) {
        bags[i].id = i + 1;
        bags[i].destination = rand() % NUM_DESTINATIONS + 1;
        bags[i].handler = -1;
    }
    for (i = 0; i < NUM_HANDLERS; i++) {
        handler_counts[i] = 0;
    }
}

void print_handler_stats() {
    int i;
    for (i = 0; i < NUM_HANDLERS; i++) {
        printf("Handler %d handled %d bags\n", i + 1, handler_counts[i]);
    }
}

int main() {
    int i, j, k;
    initialize();
    int num_steps = 0;
    while (1) {
        for (i = 0; i < NUM_BAGS; i++) {
            if (bags[i].handler == -1) {
                int destination_handler = rand() % NUM_HANDLERS;
                while (handler_counts[destination_handler] >= 3) {
                    destination_handler = (destination_handler + 1) % NUM_HANDLERS;
                }
                bags[i].handler = destination_handler + 1;
                handler_counts[bags[i].handler - 1]++;
                printf("Bag %d assigned to Handler %d\n", i + 1, bags[i].handler);
            }
        }
        for (i = 0; i < NUM_HANDLERS; i++) {
            for (j = 0; j < NUM_BAGS; j++) {
                if (bags[j].handler == i + 1) {
                    if (bags[j].destination == rand() % NUM_DESTINATIONS + 1) {
                        printf("Bag %d delivered by Handler %d\n", j + 1, i + 1);
                        bags[j].handler = -1;
                        handler_counts[i]--;
                    }
                }
            }
        }
        num_steps++;
        if (num_steps == 100) {
            print_handler_stats();
            break;
        }
    }
    return 0;
}