//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_TRIALS 1000
#define MAX_ALIENS 10
#define EARTH_POPULATION 7e9

int main() {
    srand(time(NULL));

    int num_aliens = 0;
    int num_trials = 0;
    int num_invasions = 0;

    printf("Alien Invasion Probability Calculator\n");
    printf("===============================\n");
    printf("The aliens are coming! Will they invade Earth?\n");
    printf("Let's find out...\n\n");

    while (num_aliens < MAX_ALIENS && num_trials < MAX_TRIALS) {
        num_trials++;

        int alien_type = rand() % 3;
        switch (alien_type) {
            case 0:
                printf("A peaceful alien has arrived.\n");
                break;
            case 1:
                printf("A curious alien has arrived.\n");
                break;
            case 2:
                printf("A hostile alien has arrived.\n");
                num_invasions++;
                break;
            default:
                printf("An unknown alien has arrived.\n");
                break;
        }

        if (num_aliens == MAX_ALIENS) {
            printf("\nAll aliens have arrived.\n");
        }
    }

    if (num_invasions > 0) {
        printf("\nInvasion probability: %.2f%%\n", (float)num_invasions / num_trials * 100);
    } else {
        printf("\nNo invasions detected.\n");
    }

    return 0;
}