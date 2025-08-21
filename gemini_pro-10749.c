//GEMINI-pro DATASET v1.0 Category: Time Travel Simulator ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the number of time periods
#define NUM_PERIODS 5

// Define the time range for each period
struct TimePeriod {
    int start;
    int end;
};

struct TimePeriod periods[NUM_PERIODS] = {
    { 1900, 1949 },
    { 1950, 1999 },
    { 2000, 2049 },
    { 2050, 2099 },
    { 2100, 2149 }
};

// Get a random time period
struct TimePeriod get_random_period() {
    int random_index = rand() % NUM_PERIODS;
    return periods[random_index];
}

// Simulate time travel by generating events
void simulate_time_travel(struct TimePeriod period) {
    // Generate a random event
    int event_type = rand() % 3;

    // Print the event
    switch (event_type) {
        case 0:
            printf("You met a famous person: ");
            break;
        case 1:
            printf("You witnessed a historical event: ");
            break;
        case 2:
            printf("You made a significant contribution to society: ");
            break;
    }

    // Print the event details
    switch (event_type) {
        case 0:
            printf("Albert Einstein\n");
            break;
        case 1:
            printf("The signing of the Declaration of Independence\n");
            break;
        case 2:
            printf("You invented the cure for cancer\n");
            break;
    }
}

int main() {
    // Initialize the random number generator
    srand(time(NULL));

    // Get a random time period
    struct TimePeriod period = get_random_period();

    // Print the time period
    printf("Time period: %d-%d\n", period.start, period.end);

    // Simulate time travel in the specified period
    simulate_time_travel(period);

    return 0;
}