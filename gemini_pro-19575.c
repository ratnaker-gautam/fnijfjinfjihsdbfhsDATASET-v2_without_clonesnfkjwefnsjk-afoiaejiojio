//GEMINI-pro DATASET v1.0 Category: Browser Plugin ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct {
    double mean;
    double variance;
    double standard_deviation;
    int count;
} stats_t;

stats_t* stats_create() {
    stats_t* stats = malloc(sizeof(stats_t));
    if (!stats) {
        return NULL;
    }

    stats->mean = 0.0;
    stats->variance = 0.0;
    stats->standard_deviation = 0.0;
    stats->count = 0;

    return stats;
}

void stats_destroy(stats_t* stats) {
    free(stats);
}

void stats_add(stats_t* stats, double value) {
    stats->count++;
    stats->mean = (stats->mean * (stats->count - 1) + value) / stats->count;
    stats->variance += (value - stats->mean) * (value - stats->mean);
    stats->standard_deviation = sqrt(stats->variance / stats->count);
}

void stats_print(stats_t* stats) {
    printf("Mean: %f\n", stats->mean);
    printf("Variance: %f\n", stats->variance);
    printf("Standard deviation: %f\n", stats->standard_deviation);
    printf("Count: %d\n", stats->count);
}

int main() {
    stats_t* stats = stats_create();
    if (!stats) {
        return EXIT_FAILURE;
    }

    // Add some values to the stats object
    stats_add(stats, 1.0);
    stats_add(stats, 2.0);
    stats_add(stats, 3.0);

    // Print the stats object
    stats_print(stats);

    // Destroy the stats object
    stats_destroy(stats);

    return EXIT_SUCCESS;
}