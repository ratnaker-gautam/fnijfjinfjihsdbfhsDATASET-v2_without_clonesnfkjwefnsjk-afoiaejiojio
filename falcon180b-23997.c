//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function to generate a random number between min and max
int rand_num(int min, int max) {
    return rand() % (max - min + 1) + min;
}

// Function to simulate an alien invasion
void alien_invasion() {
    int num_aliens = rand_num(10, 50);
    int num_humans = rand_num(100, 500);

    printf("Alien Invasion Simulation:\n");
    printf("Number of aliens: %d\n", num_aliens);
    printf("Number of humans: %d\n", num_humans);

    int num_humans_survived = 0;
    for (int i = 0; i < num_humans; i++) {
        int human_strength = rand_num(1, 10);
        int alien_strength = rand_num(1, 10);

        if (human_strength > alien_strength) {
            printf("Human #%d survived the alien attack.\n", i + 1);
            num_humans_survived++;
        } else {
            printf("Human #%d was defeated by the aliens.\n", i + 1);
        }
    }

    int invasion_success = (num_humans_survived <= num_aliens / 2)? 1 : 0;

    if (invasion_success) {
        printf("The alien invasion was successful!\n");
    } else {
        printf("The humans successfully defended against the alien invasion.\n");
    }
}

// Main function
int main() {
    srand(time(NULL));

    int num_simulations = rand_num(1, 10);

    for (int i = 0; i < num_simulations; i++) {
        alien_invasion();
    }

    return 0;
}