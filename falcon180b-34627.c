//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_TRIES 10000
#define MAX_NUM_DAYS 365
#define NUM_DAYS_IN_YEAR 365
#define NUM_HOURS_IN_DAY 24
#define NUM_MINUTES_IN_HOUR 60
#define NUM_SECONDS_IN_MINUTE 60
#define NUM_SECONDS_IN_HOUR (NUM_MINUTES_IN_HOUR * NUM_SECONDS_IN_MINUTE)
#define NUM_SECONDS_IN_DAY (NUM_HOURS_IN_DAY * NUM_SECONDS_IN_HOUR)
#define NUM_SECONDS_IN_YEAR (NUM_DAYS_IN_YEAR * NUM_SECONDS_IN_DAY)

int main(int argc, char *argv[]) {
    srand(time(NULL));

    int num_tries = 0;
    int num_successful_invasions = 0;

    printf("Welcome to the Alien Invasion Probability Calculator!\n\n");
    printf("We will be running %d simulations to determine the likelihood of an alien invasion.\n\n", MAX_NUM_TRIES);

    while (num_tries < MAX_NUM_TRIES) {
        num_tries++;

        if (simulate_alien_invasion()) {
            num_successful_invasions++;
        }
    }

    double invasion_probability = (double)num_successful_invasions / MAX_NUM_TRIES;

    printf("Out of %d simulations, there were %d successful alien invasions.\n", MAX_NUM_TRIES, num_successful_invasions);
    printf("The probability of an alien invasion is %.2f%%.\n", invasion_probability * 100);

    return 0;
}

int simulate_alien_invasion() {
    int num_spaceships = rand() % 10 + 1;
    int num_defenders = rand() % 10 + 1;
    int num_seconds_to_defeat_defenders = rand() % 10 + 1;

    if (num_spaceships * NUM_SECONDS_IN_YEAR / num_seconds_to_defeat_defenders < num_defenders) {
        return 1;
    }

    return 0;
}