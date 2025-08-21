//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_ALIENS 1000
#define MAX_NUM_INVASIONS 100

typedef struct {
    int num_aliens;
    int num_invasions;
    int num_successful_invasions;
    double probability;
} AlienInvasionStats;

void calculate_probability(AlienInvasionStats* stats) {
    stats->probability = ((double)stats->num_successful_invasions / stats->num_invasions) * 100.0;
}

int main() {
    int num_aliens = 0;
    int num_invasions = 0;
    int num_successful_invasions = 0;
    int i;
    int num_attempts;
    int num_successes;
    AlienInvasionStats stats;

    srand(time(NULL));

    // Simulate a large number of alien invasions
    for (i = 0; i < MAX_NUM_INVASIONS; i++) {
        num_aliens = rand() % MAX_NUM_ALIENS + 1;
        num_attempts = num_aliens * 10;
        num_successes = 0;

        while (num_successes < num_aliens && num_attempts > 0) {
            if (rand() % 2 == 0) {
                num_successes++;
            }
            num_attempts--;
        }

        if (num_successes == num_aliens) {
            num_successful_invasions++;
        }
        num_invasions++;
    }

    // Calculate the probability of a successful alien invasion
    stats.num_aliens = num_aliens;
    stats.num_invasions = num_invasions;
    stats.num_successful_invasions = num_successful_invasions;
    calculate_probability(&stats);

    // Print the results
    printf("Number of aliens per invasion: %d\n", stats.num_aliens);
    printf("Number of invasions: %d\n", stats.num_invasions);
    printf("Number of successful invasions: %d\n", stats.num_successful_invasions);
    printf("Probability of a successful invasion: %.2f%%\n", stats.probability);

    return 0;
}