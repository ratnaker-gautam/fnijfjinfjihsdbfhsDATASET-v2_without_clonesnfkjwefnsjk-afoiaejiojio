//Falcon-180B DATASET v1.0 Category: Weather simulation ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_DAYS 365
#define MIN_TEMP -30
#define MAX_TEMP 50

struct Day {
    int temperature;
    char weather[20];
};

void init_day(struct Day* day, int start_temp) {
    day->temperature = start_temp;
    sprintf(day->weather, "Sunny");
}

void simulate_day(struct Day* day) {
    int change = rand() % 6 - 3;
    day->temperature += change;
    if (day->temperature < MIN_TEMP) {
        sprintf(day->weather, "Snowy");
    } else if (day->temperature > MAX_TEMP) {
        sprintf(day->weather, "Hot");
    } else {
        sprintf(day->weather, "Mild");
    }
}

void print_day(struct Day* day) {
    printf("Day %d: %s, %d degrees\n", day->temperature, day->weather, day->temperature);
}

int main() {
    srand(time(NULL));

    struct Day days[NUM_DAYS];

    for (int i = 0; i < NUM_DAYS; i++) {
        init_day(&days[i], rand() % (MAX_TEMP - MIN_TEMP + 1) + MIN_TEMP);
    }

    for (int i = 0; i < NUM_DAYS; i++) {
        simulate_day(&days[i]);
        print_day(&days[i]);
    }

    return 0;
}