//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_TIME_TRAVELERS 5
#define MAX_TIME_TRAVEL_DISTANCE 1000
#define TIME_TRAVEL_SPEED 1.21 //gigawatts

struct time_traveler {
    int id;
    double current_time;
    double destination_time;
    double current_position;
    double destination_position;
};

void initialize_time_traveler(struct time_traveler *tt, int id) {
    tt->id = id;
    tt->current_time = time(NULL);
    tt->current_position = 0;
    tt->destination_time = 0;
    tt->destination_position = 0;
}

void set_destination(struct time_traveler *tt, int destination_time, double destination_position) {
    tt->destination_time = destination_time;
    tt->destination_position = destination_position;
}

void time_travel(struct time_traveler *tt) {
    double distance = fabs(tt->destination_position - tt->current_position);
    double time_to_travel = distance / TIME_TRAVEL_SPEED;
    double new_time = tt->current_time + time_to_travel;

    if (new_time > tt->destination_time) {
        printf("Time traveler %d arrived at %ld\n", tt->id, tt->destination_time);
        return;
    }

    tt->current_time = new_time;
    tt->current_position = tt->destination_position;
}

int main() {
    struct time_traveler time_travelers[NUM_TIME_TRAVELERS];

    for (int i = 0; i < NUM_TIME_TRAVELERS; i++) {
        initialize_time_traveler(&time_travelers[i], i);
    }

    srand(time(NULL));

    for (int i = 0; i < NUM_TIME_TRAVELERS; i++) {
        set_destination(&time_travelers[i], rand() % MAX_TIME_TRAVEL_DISTANCE, i * 10);
    }

    for (int i = 0; i < NUM_TIME_TRAVELERS; i++) {
        time_travel(&time_travelers[i]);
    }

    return 0;
}