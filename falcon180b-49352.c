//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_TRIALS 1000
#define MAX_ALIENS 100

void initialize_aliens(int aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i] = rand() % 2;
    }
}

int main() {
    srand(time(NULL));

    int num_aliens = rand() % MAX_ALIENS + 1;
    int aliens[MAX_ALIENS];
    initialize_aliens(aliens, num_aliens);

    int num_successful_invasions = 0;

    for (int i = 0; i < NUM_TRIALS; i++) {
        int num_invaders = rand() % num_aliens + 1;
        int num_defenders = rand() % num_aliens + 1;

        int num_successful_invaders = 0;
        for (int j = 0; j < num_invaders; j++) {
            if (aliens[j] == 1) {
                num_successful_invaders++;
            }
        }

        int num_successful_defenders = 0;
        for (int j = 0; j < num_defenders; j++) {
            if (aliens[j] == 0) {
                num_successful_defenders++;
            }
        }

        if (num_successful_invaders > num_successful_defenders) {
            num_successful_invasions++;
        }
    }

    double invasion_probability = ((double) num_successful_invasions / NUM_TRIALS) * 100.0;

    printf("The probability of an alien invasion is %.2f%%\n", invasion_probability);

    return 0;
}