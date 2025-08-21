//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: active
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#define NUM_STARS 100000
#define NUM_ALIENS 100
#define NUM_EARTHS 1

typedef struct {
    double x, y;
} Star;

typedef struct {
    double x, y;
    int isAlien;
} Alien;

void initializeStars(Star *stars) {
    for (int i = 0; i < NUM_STARS; i++) {
        stars[i].x = (double) rand() / RAND_MAX;
        stars[i].y = (double) rand() / RAND_MAX;
    }
}

void initializeAliens(Alien *aliens) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = (double) rand() / RAND_MAX;
        aliens[i].y = (double) rand() / RAND_MAX;
        aliens[i].isAlien = 1;
    }
}

int checkProximity(Star star, Alien alien) {
    double distance = sqrt(pow(star.x - alien.x, 2) + pow(star.y - alien.y, 2));
    return (distance < 0.1) ? 1 : 0;
}

int main() {
    srand(time(NULL));

    Star stars[NUM_STARS];
    Alien aliens[NUM_ALIENS];

    initializeStars(stars);
    initializeAliens(aliens);

    int numEarths = 0;

    for (int i = 0; i < NUM_STARS; i++) {
        for (int j = 0; j < NUM_ALIENS; j++) {
            if (checkProximity(stars[i], aliens[j]) == 1) {
                printf("Alien invasion detected at star (%lf, %lf)\n", stars[i].x, stars[i].y);
                goto end;
            }
            if (stars[i].x == 0.5 && stars[i].y == 0.5) {
                numEarths++;
            }
        }
    }

    printf("No alien invasion detected. Earths found: %d\n", numEarths);

end:
    return 0;
}