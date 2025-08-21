//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_SAMPLES 1000000
#define NUM_ALIENS 100

typedef struct {
    int id;
    int position;
    int velocity;
    int direction;
} Alien;

void init_aliens(Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].id = i;
        aliens[i].position = rand() % 100;
        aliens[i].velocity = rand() % 10 + 1;
        aliens[i].direction = rand() % 2;
    }
}

int check_invasion(Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].position == 0) {
            return 1;
        }
    }
    return 0;
}

int main(int argc, char *argv[]) {
    srand(time(NULL));

    Alien aliens[NUM_ALIENS];
    init_aliens(aliens, NUM_ALIENS);

    int num_invaded = 0;
    for (int i = 0; i < NUM_SAMPLES; i++) {
        for (int j = 0; j < NUM_ALIENS; j++) {
            if (aliens[j].position > 0) {
                aliens[j].position--;
            } else if (aliens[j].position == 0 && aliens[j].direction == 1) {
                aliens[j].direction = 0;
            } else if (aliens[j].position == 0 && aliens[j].direction == 0) {
                num_invaded++;
            }
        }
    }

    double invasion_probability = (double)num_invaded / NUM_SAMPLES;

    printf("Invasion probability: %.2f%%\n", invasion_probability * 100);

    return 0;
}