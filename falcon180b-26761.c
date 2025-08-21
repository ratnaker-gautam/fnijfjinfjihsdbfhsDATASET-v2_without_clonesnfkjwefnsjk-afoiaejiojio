//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define CHANCE_OF_INVASION 0.01
#define INVASION_THRESHOLD 50

typedef struct {
    int x;
    int y;
    int z;
    int species;
} Alien;

void initialize_aliens(Alien aliens[]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 1000;
        aliens[i].y = rand() % 1000;
        aliens[i].z = rand() % 1000;
        aliens[i].species = rand() % 10;
    }
}

int count_aliens(Alien aliens[], int threshold) {
    int count = 0;
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].species >= threshold) {
            count++;
        }
    }
    return count;
}

int main() {
    srand(time(NULL));
    Alien aliens[MAX_ALIENS];
    initialize_aliens(aliens);

    int invasion_threshold = INVASION_THRESHOLD;
    int num_invaders = 0;

    while (num_invaders < invasion_threshold) {
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].species >= invasion_threshold) {
                num_invaders++;
            }
        }
        if (num_invaders < invasion_threshold) {
            for (int i = 0; i < MAX_ALIENS; i++) {
                if (aliens[i].species < invasion_threshold) {
                    aliens[i].species++;
                }
            }
        }
    }

    printf("Invasion imminent! %d aliens of species %d or higher have been detected.\n", num_invaders, invasion_threshold);

    return 0;
}