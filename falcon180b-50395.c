//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_VALUE 1000
#define NUM_TRIALS 10000

int main() {
    int i, j, count = 0;
    int num_aliens = 0;
    int num_visits = 0;
    int num_invasions = 0;
    int num_destructions = 0;
    int num_friendly = 0;
    int num_hostile = 0;
    int num_neutral = 0;

    srand(time(NULL));

    for (i = 0; i < NUM_TRIALS; i++) {
        num_aliens = rand() % MAX_VALUE + 1;
        count = 0;

        for (j = 0; j < num_aliens; j++) {
            if (rand() % 3 == 0) {
                num_friendly++;
            } else if (rand() % 3 == 1) {
                num_hostile++;
            } else {
                num_neutral++;
            }

            if (num_friendly > 0 && num_hostile > 0) {
                break;
            }

            count++;

            if (count == MAX_VALUE) {
                num_invasions++;
                break;
            }
        }

        if (num_friendly > 0 && num_hostile > 0) {
            num_visits++;
        }
    }

    printf("Number of visits: %d\n", num_visits);
    printf("Number of invasions: %d\n", num_invasions);
    printf("Number of friendly aliens: %d\n", num_friendly);
    printf("Number of hostile aliens: %d\n", num_hostile);
    printf("Number of neutral aliens: %d\n", num_neutral);
    printf("Probability of invasion: %.2f%%\n", (float)num_invasions / NUM_TRIALS * 100);

    return 0;
}