//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

#define LARGE_NUMBER 1000000000

int main() {
    int num_attempts;
    int num_successful_attempts;
    double probability;
    int i;
    int planet_index;
    int planet_destroyed;
    char again;

    srand(time(NULL));

    // Initialize the number of attempts
    num_attempts = 0;

    // Initialize the number of successful attempts
    num_successful_attempts = 0;

    // Initialize the probability of a successful invasion
    probability = 0.01;

    // Loop until the user decides to quit
    do {
        // Simulate the invasion attempts
        for (i = 0; i < 100; i++) {
            // Generate a random number between 0 and 1
            double rand_num = rand() / (double)RAND_MAX;

            // If the random number is less than or equal to the probability,
            // the invasion was successful
            if (rand_num <= probability) {
                num_successful_attempts++;
            }

            // Increment the number of attempts
            num_attempts++;
        }

        // Calculate the probability of a successful invasion
        probability = (double)num_successful_attempts / num_attempts;

        // Ask the user if they want to try again
        printf("Do you want to try again? (y/n) ");
        scanf("%c", &again);
    } while (again == 'y' || again == 'Y');

    return 0;
}