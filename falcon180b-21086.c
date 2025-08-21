//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SIMULATIONS 1000
#define NUM_CIVILIZATIONS 100000
#define MAX_YEARS 100000
#define MIN_YEARS 10
#define INCREMENT_YEARS 10
#define NUM_PROBABILITIES 10

int main() {
    int i, j, k;
    int num_civilizations, num_probabilities;
    int num_simulations = NUM_SIMULATIONS;
    int num_years = MIN_YEARS;
    int num_extinctions = 0;
    int num_contacts = 0;
    int num_contact_extinctions = 0;
    float probability[NUM_PROBABILITIES];

    srand(time(NULL));

    // Initialize probabilities
    for (i = 0; i < NUM_PROBABILITIES; i++) {
        probability[i] = ((float) rand() / RAND_MAX) * 100;
    }

    // Simulate invasions
    for (i = 0; i < num_simulations; i++) {
        num_civilizations = NUM_CIVILIZATIONS;
        num_extinctions = 0;
        num_contacts = 0;
        num_contact_extinctions = 0;

        for (j = 0; j < num_civilizations; j++) {
            if (rand() % 100 < probability[0]) { // Invasion occurs
                num_extinctions++;
            } else if (rand() % 100 < probability[1]) { // Contact occurs
                num_contacts++;
                if (rand() % 100 < probability[2]) { // Extinction occurs
                    num_contact_extinctions++;
                }
            }
        }

        if (num_extinctions == num_civilizations) {
            printf("All civilizations were destroyed in %d years.\n", num_years);
        } else if (num_contacts > 0 && num_contact_extinctions == num_contacts) {
            printf("All contacted civilizations were destroyed in %d years.\n", num_years);
        } else if (num_contacts > 0 && num_contact_extinctions < num_contacts) {
            printf("Some civilizations were contacted but not destroyed in %d years.\n", num_years);
        } else {
            printf("No invasions occurred in %d years.\n", num_years);
        }

        num_years += INCREMENT_YEARS;
    }

    return 0;
}