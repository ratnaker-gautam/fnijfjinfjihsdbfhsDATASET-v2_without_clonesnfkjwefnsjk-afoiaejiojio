//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: genious
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000000
#define MAX_DISTANCE 1000000
#define MIN_DISTANCE 6371
#define EARTH_RADIUS 6371
#define PI 3.14159265358979323846
#define G 6.674e-11
#define MASS_EARTH 5.972e24
#define DAYS_IN_YEAR 365.25

int main() {
    srand(time(NULL));
    int num_trials = 0;
    int num_successful_invasions = 0;
    float average_distance = 0.0;
    float total_distance = 0.0;
    float min_distance = MAX_DISTANCE;
    float max_distance = MIN_DISTANCE;
    float total_time = 0.0;
    int year = 0;
    int month = 0;
    int day = 0;
    int hour = 0;
    int minute = 0;
    int second = 0;
    int num_invaders = 0;
    int num_successful_invaders = 0;
    float avg_invasion_time = 0.0;

    while (num_trials < MAX_TRIALS) {
        num_trials++;
        num_invaders = rand() % 101 + 1;
        float distance = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
        if (distance < EARTH_RADIUS) {
            continue;
        }
        year = rand() % 10000 + 2021;
        month = rand() % 12 + 1;
        day = rand() % 28 + 1;
        hour = rand() % 24;
        minute = rand() % 60;
        second = rand() % 60;
        total_time += (60 * 60 * 24 * (year - 2021)) + (60 * 60 * (month - 1)) + (24 * (day - 1)) + (hour) + (minute / 60.0) + (second / 3600.0);
        if (distance > max_distance) {
            max_distance = distance;
        }
        if (distance < min_distance) {
            min_distance = distance;
        }
        total_distance += distance;
        if (distance <= (2 * EARTH_RADIUS)) {
            num_successful_invasions++;
            num_successful_invaders += num_invaders;
        }
    }

    printf("Total number of trials: %d\n", num_trials);
    printf("Number of successful invasions: %d\n", num_successful_invasions);
    printf("Average distance from Earth: %.2f km\n", total_distance / num_trials);
    printf("Minimum distance from Earth: %.2f km\n", min_distance);
    printf("Maximum distance from Earth: %.2f km\n", max_distance);
    printf("Average invasion time: %.2f years\n", total_time / num_successful_invasions);
    printf("Average number of invaders per successful invasion: %.2f\n", (float)num_successful_invaders / num_successful_invasions);

    return 0;
}