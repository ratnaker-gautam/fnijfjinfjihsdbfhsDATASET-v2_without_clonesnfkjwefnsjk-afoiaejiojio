//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 100000
#define NUM_INVADERS 10
#define NUM_PEOPLE 1000

int main() {
    srand(time(NULL));
    int numInvaders = NUM_INVADERS;
    int numTrials = NUM_TRIALS;
    int numPeople = NUM_PEOPLE;
    int numInvadersRemaining = numInvaders;
    int numTrialsRemaining = numTrials;
    int numPeopleRemaining = numPeople;
    int numInvadersCaptured = 0;
    int numTrialsCaptured = 0;
    int numPeopleCaptured = 0;

    // Loop through each trial
    while (numTrialsRemaining > 0) {
        // Loop through each invader
        for (int i = 0; i < numInvadersRemaining; i++) {
            // Loop through each person
            for (int j = 0; j < numPeopleRemaining; j++) {
                // Generate a random number between 0 and 1
                double randomNumber = rand() / (double)RAND_MAX;

                // If the random number is less than or equal to 0.5, the person is captured
                if (randomNumber <= 0.5) {
                    numPeopleCaptured++;
                    numPeopleRemaining--;
                }
                // If the random number is greater than 0.5, the invader is captured
                else if (randomNumber > 0.5) {
                    numInvadersCaptured++;
                    numInvadersRemaining--;
                }
            }
        }
        // Decrement the number of trials remaining
        numTrialsRemaining--;
    }

    // Calculate the probability of an invasion
    double probability = (double)numInvadersCaptured / numTrials;

    // Print the results
    printf("Number of Invaders: %d\n", numInvaders);
    printf("Number of Trials: %d\n", numTrials);
    printf("Number of People: %d\n", numPeople);
    printf("Number of Invaders Captured: %d\n", numInvadersCaptured);
    printf("Number of Trials Captured: %d\n", numTrialsCaptured);
    printf("Number of People Captured: %d\n", numPeopleCaptured);
    printf("Probability of Invasion: %.2f%%\n", probability * 100);

    return 0;
}