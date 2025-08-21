//Falcon-180B DATASET v1.0 Category: Airport Baggage Handling Simulation ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_BAGGAGES 100
#define NUM_DESTINATIONS 10
#define MAX_DELAY_TIME 10

struct baggage {
    int id;
    int destination;
    int delay;
    int status;
};

struct baggage baggages[NUM_BAGGAGES];

void initialize_baggage() {
    int i;
    for (i = 0; i < NUM_BAGGAGES; i++) {
        baggages[i].id = i + 1;
        baggages[i].destination = rand() % NUM_DESTINATIONS + 1;
        baggages[i].delay = rand() % MAX_DELAY_TIME + 1;
        baggages[i].status = 0;
    }
}

void print_baggage() {
    int i;
    for (i = 0; i < NUM_BAGGAGES; i++) {
        printf("Baggage %d: Destination %d, Delay %d, Status %d\n", baggages[i].id, baggages[i].destination, baggages[i].delay, baggages[i].status);
    }
}

void simulate_baggage_handling() {
    int i;
    int num_handled = 0;
    int num_delayed = 0;
    int num_lost = 0;

    srand(time(NULL));
    initialize_baggage();

    while (num_handled < NUM_BAGGAGES) {
        int baggage_id = rand() % NUM_BAGGAGES;
        if (baggages[baggage_id].status == 0) {
            int destination = baggages[baggage_id].destination;
            int delay = baggages[baggage_id].delay;

            printf("Handling baggage %d to destination %d with delay %d\n", baggage_id, destination, delay);

            if (delay > MAX_DELAY_TIME) {
                baggages[baggage_id].status = 1;
                num_delayed++;
            } else {
                baggages[baggage_id].status = 2;
                num_handled++;
            }
        }
    }

    printf("Number of handled baggages: %d\n", num_handled);
    printf("Number of delayed baggages: %d\n", num_delayed);
    printf("Number of lost baggages: %d\n", num_lost);

    print_baggage();
}

int main() {
    simulate_baggage_handling();
    return 0;
}