//Falcon-180B DATASET v1.0 Category: Time Travel Simulator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define NUM_TIME_TRAVELERS 5
#define MAX_TIME_TRAVEL_DISTANCE 1000
#define MAX_TIME_TRAVEL_YEARS 100

typedef struct {
    int id;
    int current_year;
    int target_year;
    int current_distance;
    int target_distance;
    int time_travel_duration;
} TimeTraveler;

void initialize_time_travelers(TimeTraveler* travelers) {
    for (int i = 0; i < NUM_TIME_TRAVELERS; i++) {
        travelers[i].id = i;
        travelers[i].current_year = 2022;
        travelers[i].target_year = 2022 + rand() % MAX_TIME_TRAVEL_YEARS;
        travelers[i].current_distance = 0;
        travelers[i].target_distance = rand() % MAX_TIME_TRAVEL_DISTANCE;
        travelers[i].time_travel_duration = rand() % 10 + 1;
    }
}

void print_time_travelers(TimeTraveler* travelers) {
    for (int i = 0; i < NUM_TIME_TRAVELERS; i++) {
        printf("Time traveler %d:\n", travelers[i].id);
        printf("Current year: %d\n", travelers[i].current_year);
        printf("Target year: %d\n", travelers[i].target_year);
        printf("Current distance: %d\n", travelers[i].current_distance);
        printf("Target distance: %d\n", travelers[i].target_distance);
        printf("Time travel duration: %d years\n\n", travelers[i].time_travel_duration);
    }
}

void time_travel(TimeTraveler* travelers, int current_year) {
    for (int i = 0; i < NUM_TIME_TRAVELERS; i++) {
        if (travelers[i].current_year == current_year) {
            travelers[i].current_distance += 1;
            if (travelers[i].current_distance >= travelers[i].target_distance) {
                travelers[i].current_year = travelers[i].target_year;
                travelers[i].current_distance = 0;
            }
        }
    }
}

int main() {
    srand(time(NULL));
    TimeTraveler travelers[NUM_TIME_TRAVELERS];
    initialize_time_travelers(travelers);

    int current_year = 2022;
    while (current_year <= 2050) {
        print_time_travelers(travelers);
        time_travel(travelers, current_year);
        current_year++;
    }

    return 0;
}