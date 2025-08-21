//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_NUM_CIVILIZATIONS 1000
#define MAX_NUM_YEARS 10000

struct Civilization {
    int is_alive;
    int year_of_death;
};

int main() {
    srand(time(NULL));

    int num_civilizations = rand() % MAX_NUM_CIVILIZATIONS + 1;
    struct Civilization civilizations[MAX_NUM_CIVILIZATIONS];

    for (int i = 0; i < num_civilizations; i++) {
        civilizations[i].is_alive = 1;
        civilizations[i].year_of_death = rand() % MAX_NUM_YEARS + 1;
    }

    int num_years_passed = 0;
    while (num_years_passed < MAX_NUM_YEARS) {
        int num_civilizations_alive = 0;

        for (int i = 0; i < num_civilizations; i++) {
            if (civilizations[i].is_alive && civilizations[i].year_of_death == num_years_passed) {
                civilizations[i].is_alive = 0;
            }

            if (civilizations[i].is_alive) {
                num_civilizations_alive++;
            }
        }

        if (num_civilizations_alive == 0) {
            break;
        }

        num_years_passed++;
    }

    int num_civilizations_invaded = num_years_passed - civilizations[0].year_of_death;

    double probability_of_invasion = (double)num_civilizations_invaded / (double)MAX_NUM_YEARS;

    printf("The probability of an alien invasion occurring within the next %d years is %.2f%%\n", MAX_NUM_YEARS, probability_of_invasion * 100);

    return 0;
}