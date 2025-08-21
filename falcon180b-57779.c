//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: minimalist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ATTEMPTS 1000
#define MAX_FACTORS 10

int main() {
    srand(time(NULL));
    int num_attempts = 0;
    int num_factors = 0;
    int num_successful_attempts = 0;
    int num_successful_factors = 0;
    int num_attempts_per_success = 0;
    int num_factors_per_success = 0;
    int num_attempts_per_factor = 0;
    int num_factors_per_attempt = 0;
    float invasions_per_year = 0.0;
    float invasions_per_century = 0.0;
    float invasions_per_millenium = 0.0;

    printf("Alien Invasion Probability Calculator\n");
    printf("===============================\n");

    while (num_attempts < MAX_ATTEMPTS) {
        num_attempts++;

        int num_aliens = rand() % 101;
        int num_humans = rand() % 101;

        if (num_aliens > num_humans) {
            num_successful_attempts++;
        }

        if (num_attempts % 10 == 0) {
            printf("Invasion attempt #%d...\n", num_attempts);
        }
    }

    num_attempts_per_success = num_attempts / num_successful_attempts;
    num_factors_per_success = num_successful_attempts / num_successful_factors;
    num_attempts_per_factor = num_successful_attempts / num_factors;
    num_factors_per_attempt = num_factors / num_attempts;

    invasions_per_year = (float)num_successful_attempts / num_attempts;
    invasions_per_century = invasions_per_year * 100;
    invasions_per_millenium = invasions_per_century * 10;

    printf("\nInvasion probability statistics:\n");
    printf("---------------------------------\n");
    printf("Total invasion attempts: %d\n", num_attempts);
    printf("Successful invasion attempts: %d\n", num_successful_attempts);
    printf("Invasions per year: %.2f\n", invasions_per_year);
    printf("Invasions per century: %.2f\n", invasions_per_century);
    printf("Invasions per millenium: %.2f\n", invasions_per_millenium);

    return 0;
}