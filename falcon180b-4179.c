//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000000
#define MAX_NUM_ALIENS 1000
#define MAX_NUM_PLANETS 1000
#define MAX_NUM_DISTRICTS 1000
#define MAX_NUM_PEOPLE 1000

int num_aliens = 0;
int num_planets = 0;
int num_districts = 0;
int num_people = 0;

double probability = 0.0;

void initialize() {
    srand(time(NULL));
    num_aliens = rand() % MAX_NUM_ALIENS + 1;
    num_planets = rand() % MAX_NUM_PLANETS + 1;
    num_districts = rand() % MAX_NUM_DISTRICTS + 1;
    num_people = rand() % MAX_NUM_PEOPLE + 1;
    probability = 0.0;
}

void calculate_probability() {
    int num_trials = 0;
    int num_successes = 0;
    int num_districts_invaded = 0;
    int num_people_abducted = 0;

    for (int i = 0; i < MAX_TRIALS; i++) {
        num_districts_invaded = 0;
        num_people_abducted = 0;

        for (int j = 0; j < num_districts; j++) {
            int num_people_in_district = rand() % num_people + 1;
            int num_people_abducted_in_district = rand() % num_people_in_district + 1;

            if (num_people_abducted_in_district >= num_people_abducted) {
                num_people_abducted = num_people_abducted_in_district;
            }

            num_districts_invaded++;
        }

        if (num_districts_invaded >= num_districts) {
            num_successes++;
        }

        num_trials++;
    }

    probability = (double) num_successes / num_trials;
}

void print_results() {
    printf("Number of aliens: %d\n", num_aliens);
    printf("Number of planets: %d\n", num_planets);
    printf("Number of districts: %d\n", num_districts);
    printf("Number of people: %d\n", num_people);
    printf("Probability of invasion: %.2f%%\n", probability * 100.0);
}

int main() {
    initialize();
    calculate_probability();
    print_results();

    return 0;
}