//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define MAX_ALIENS 1000000
#define MAX_SATELLITES 100
#define PROB_ALIEN_DETECT 0.01
#define PROB_SATELLITE_FAILURE 0.05

struct alien {
    int id;
    int x, y;
    int detected;
};

struct satellite {
    int id;
    int status;
};

void init_aliens(struct alien *aliens)
{
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].id = i;
        aliens[i].x = (int)(rand() % 100);
        aliens[i].y = (int)(rand() % 100);
        aliens[i].detected = 0;
    }
}

void init_satellites(struct satellite *satellites)
{
    for (int i = 0; i < MAX_SATELLITES; i++) {
        satellites[i].id = i;
        satellites[i].status = 1;
    }
}

void calculate_alien_invasion_probability(struct alien *aliens, struct satellite *satellites)
{
    double prob_invasion = 0.0;
    int num_detected_aliens = 0;

    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].detected == 1) {
            num_detected_aliens++;
            if (satellites[aliens[i].x].status == 0) {
                prob_invasion += PROB_ALIEN_DETECT * PROB_SATELLITE_FAILURE;
            } else {
                prob_invasion += PROB_ALIEN_DETECT;
            }
        }
    }

    prob_invasion /= MAX_ALIENS;

    printf("Alien Invasion Probability: %.6f\n", prob_invasion);
}

int main()
{
    srand(time(NULL));

    struct alien aliens[MAX_ALIENS];
    struct satellite satellites[MAX_SATELLITES];

    init_aliens(aliens);
    init_satellites(satellites);

    for (int i = 0; i < MAX_ALIENS; i++) {
        int x = aliens[i].x;
        int y = aliens[i].y;

        double prob_detect = (double)rand() / RAND_MAX;

        if (prob_detect < PROB_ALIEN_DETECT) {
            aliens[i].detected = 1;

            int prob_satellite_failure = (double)rand() / RAND_MAX;
            if (prob_satellite_failure < PROB_SATELLITE_FAILURE) {
                satellites[x].status = 0;
            }
        }
    }

    calculate_alien_invasion_probability(aliens, satellites);

    return 0;
}