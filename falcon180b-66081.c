//Falcon-180B DATASET v1.0 Category: Traffic Light Controller ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <math.h>

#define NUM_CROSSINGS 4
#define MAX_WAIT_TIME 10
#define MIN_GREEN_TIME 5
#define MAX_GREEN_TIME 15

typedef struct {
    int id;
    int waiting_time;
    int green_time;
} Crossing;

void initialize_crossings(Crossing crossings[NUM_CROSSINGS]) {
    srand(time(NULL));
    for (int i = 0; i < NUM_CROSSINGS; i++) {
        crossings[i].id = i + 1;
        crossings[i].waiting_time = rand() % MAX_WAIT_TIME + 1;
        crossings[i].green_time = rand() % (MAX_GREEN_TIME - MIN_GREEN_TIME + 1) + MIN_GREEN_TIME;
    }
}

void print_crossings(Crossing crossings[NUM_CROSSINGS]) {
    for (int i = 0; i < NUM_CROSSINGS; i++) {
        printf("Crossing %d: Waiting time = %d, Green time = %d\n", crossings[i].id, crossings[i].waiting_time, crossings[i].green_time);
    }
}

void update_crossings(Crossing crossings[NUM_CROSSINGS]) {
    for (int i = 0; i < NUM_CROSSINGS; i++) {
        crossings[i].waiting_time--;
        if (crossings[i].waiting_time == 0) {
            crossings[i].waiting_time = crossings[i].green_time;
            printf("Crossing %d turns green\n", crossings[i].id);
        }
    }
}

int main() {
    Crossing crossings[NUM_CROSSINGS];
    initialize_crossings(crossings);
    print_crossings(crossings);

    while (1) {
        update_crossings(crossings);
        sleep(1);
    }

    return 0;
}