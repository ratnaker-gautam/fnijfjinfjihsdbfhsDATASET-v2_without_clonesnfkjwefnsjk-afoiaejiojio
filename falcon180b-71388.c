//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define BAGGAGE_MAX 100
#define BAGGAGES_PER_MINUTE 10

typedef struct {
    int id;
    int destination;
    char status;
} Baggage;

Baggage baggage[BAGGAGE_MAX];
int next_baggage = 0;
int current_time = 0;
int num_baggage_processed = 0;

void init() {
    srand(time(NULL));
    for (int i = 0; i < BAGGAGE_MAX; i++) {
        baggage[i].id = i + 1;
        baggage[i].destination = rand() % 10 + 1;
        baggage[i].status = 'A';
    }
    next_baggage = 0;
    current_time = 0;
    num_baggage_processed = 0;
}

void process_baggage() {
    if (next_baggage >= BAGGAGE_MAX) {
        next_baggage = 0;
        current_time++;
    }
    Baggage* bag = &baggage[next_baggage];
    printf("Baggage %d (destination %d) is being processed...\n", bag->id, bag->destination);
    if (bag->destination == current_time) {
        printf("Baggage %d has been successfully delivered.\n", bag->id);
        bag->status = 'D';
        num_baggage_processed++;
    } else {
        printf("Baggage %d missed its flight.\n", bag->id);
        bag->status = 'M';
    }
    next_baggage++;
}

int main() {
    init();
    while (num_baggage_processed < BAGGAGES_PER_MINUTE * 10) {
        process_baggage();
    }
    printf("Total baggage processed: %d\n", num_baggage_processed);
    return 0;
}