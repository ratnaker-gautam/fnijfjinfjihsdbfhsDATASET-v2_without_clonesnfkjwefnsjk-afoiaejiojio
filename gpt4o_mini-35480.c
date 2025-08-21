//GPT-4o-mini DATASET v1.0 Category: Traffic Flow Simulation ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>

#define ROAD_LENGTH 50
#define CAR_COUNT 10
#define EMPTY ' '
#define CAR 'C'

char road[ROAD_LENGTH];

void initialize_road() {
    for (int i = 0; i < ROAD_LENGTH; i++) {
        road[i] = EMPTY;
    }
}

void place_cars() {
    srand(time(NULL));
    for (int i = 0; i < CAR_COUNT; i++) {
        int pos;
        do {
            pos = rand() % ROAD_LENGTH;
        } while (road[pos] != EMPTY);
        road[pos] = CAR;
    }
}

void print_road() {
    printf("\r");
    for (int i = 0; i < ROAD_LENGTH; i++) {
        putchar(road[i]);
    }
    fflush(stdout);
}

int move_car(int position) {
    if (position < ROAD_LENGTH - 1 && road[position + 1] == EMPTY) {
        road[position] = EMPTY; 
        road[position + 1] = CAR; 
        return 1; 
    }
    return 0; 
}

void simulate_traffic() {
    while (1) {
        for (int i = 0; i < ROAD_LENGTH; i++) {
            if (road[i] == CAR) {
                move_car(i);
            }
        }
        print_road();
        usleep(200000); // sleep for 0.2 seconds
    }
}

int main() {
    initialize_road();
    place_cars();
    print_road();
    simulate_traffic();
    
    return 0;
}