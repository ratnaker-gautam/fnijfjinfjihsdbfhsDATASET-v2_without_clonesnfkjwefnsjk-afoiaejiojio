//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 1000
#define NUM_YEARS 10
#define NUM_ALIENS 100

// Function to calculate the probability of an alien invasion
double calculate_probability(int num_trials, int num_years) {
    double probability = 0;
    int num_invasions = 0;
    int i;

    for (i = 0; i < num_trials; i++) {
        if (invasion_occurs(num_years)) {
            num_invasions++;
        }
    }

    probability = (double) num_invasions / num_trials;

    return probability;
}

// Function to simulate an alien invasion
int invasion_occurs(int num_years) {
    int year = 0;
    int num_invasions = 0;
    int i;

    for (i = 0; i < num_years; i++) {
        if (year == 5 || year == 10) {
            if (rand() % 2 == 0) {
                num_invasions++;
            }
        }
        year++;
    }

    return num_invasions;
}

// Function to print the results
void print_results(double probability) {
    printf("The probability of an alien invasion occurring in the next %d years is %.2f%%\n", NUM_YEARS, probability * 100);
}

int main() {
    srand(time(NULL));
    double probability = calculate_probability(NUM_TRIALS, NUM_YEARS);
    print_results(probability);

    return 0;
}