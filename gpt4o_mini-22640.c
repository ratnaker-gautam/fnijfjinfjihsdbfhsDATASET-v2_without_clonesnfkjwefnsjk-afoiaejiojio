//GPT-4o-mini DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SKY_LENGTH 100
#define GALAXY_WIDTH 50
#define STARS 500
#define ALIEN_TYPE_COUNT 4
#define MIN_PROBABILITY 0.1
#define MAX_PROBABILITY 1.0

typedef struct {
    char *name;
    float probability;
} Alien;

void initializeAliens(Alien aliens[]) {
    aliens[0].name = "Dancing Zorbs";
    aliens[0].probability = ((float) rand() / RAND_MAX) * (MAX_PROBABILITY - MIN_PROBABILITY) + MIN_PROBABILITY;
    
    aliens[1].name = "Singing Quasars";
    aliens[1].probability = ((float) rand() / RAND_MAX) * (MAX_PROBABILITY - MIN_PROBABILITY) + MIN_PROBABILITY;
    
    aliens[2].name = "Whispering Galaxians";
    aliens[2].probability = ((float) rand() / RAND_MAX) * (MAX_PROBABILITY - MIN_PROBABILITY) + MIN_PROBABILITY;
    
    aliens[3].name = "Riding Shadows";
    aliens[3].probability = ((float) rand() / RAND_MAX) * (MAX_PROBABILITY - MIN_PROBABILITY) + MIN_PROBABILITY;
}

void printProbabilities(Alien aliens[]) {
    printf("\nAlien Types and their Invasion Probabilities:\n");
    for (int i = 0; i < ALIEN_TYPE_COUNT; i++) {
        printf("%s: %.2f%% chance of invasion\n", aliens[i].name, aliens[i].probability * 100);
    }
}

float calculateTotalInvasionProbability(Alien aliens[]) {
    float total = 0.0;
    for (int i = 0; i < ALIEN_TYPE_COUNT; i++) {
        total += aliens[i].probability;
    }
    return total;
}

void depictSurrealSky() {
    printf("\nA surreal sky unfolds above...\n");
    for (int row = 0; row < SKY_LENGTH; row++) {
        for (int column = 0; column < GALAXY_WIDTH; column++) {
            if (rand() % 100 < 5) {
                printf("★");
            } else {
                printf(" ");
            }
        }
        printf("\n");
    }
}

void alienInvasionDance(Alien aliens[]) {
    printf("\nThe aliens begin their dance of invasion...\n");
    for (int step = 1; step <= 5; step++) {
        printf("Step %d: ", step);
        for (int i = 0; i < ALIEN_TYPE_COUNT; i++) {
            if ((rand() % 100) < (aliens[i].probability * 100)) {
                printf("%s is invading! ", aliens[i].name);
            }
        }
        printf("\n");
        sleep(1);
    }
}

int main() {
    srand(time(NULL));

    Alien aliens[ALIEN_TYPE_COUNT];
    initializeAliens(aliens);

    depictSurrealSky();
    printProbabilities(aliens);

    float totalProbability = calculateTotalInvasionProbability(aliens);
    printf("\nTotal Invasion Probability: %.2f%%\n", totalProbability * 100);

    if (totalProbability > 1.0) {
        printf("Oh dear! The cosmic balance has shattered!\n");
    } else {
        printf("The universe sways in harmony...\n");
    }

    alienInvasionDance(aliens);

    printf("\nAs the dust settles, dreams dissolve like fog in the morning sun...\n");
    return 0;
}