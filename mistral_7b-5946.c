//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define NUM_STARS 1000000
#define NUM_EARTHS 10
#define NUM_ALIENS 100

typedef struct {
    int x;
    int y;
} Point;

Point stars[NUM_STARS];
Point earths[NUM_EARTHS];
Point aliens[NUM_ALIENS];

void init_stars() {
    int i;
    for (i = 0; i < NUM_STARS; i++) {
        stars[i].x = rand() % 100 + 1;
        stars[i].y = rand() % 100 + 1;
    }
}

void init_earths() {
    int i;
    for (i = 0; i < NUM_EARTHS; i++) {
        earths[i].x = 50 + i * 10;
        earths[i].y = 50;
    }
}

void init_aliens() {
    int i;
    for (i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % 100 + 1;
        aliens[i].y = rand() % 100 + 1;
    }
}

int check_collision(Point a, Point b) {
    return (a.x == b.x && a.y == b.y);
}

int main() {
    srand(time(NULL));
    int invasion_probability = 0;

    init_stars();
    init_earths();
    init_aliens();

    for (int i = 0; i < NUM_ALIENS; i++) {
        int j;
        for (j = 0; j < NUM_EARTHS; j++) {
            if (check_collision(aliens[i], earths[j])) {
                printf("Alien invasion detected at (%d, %d)!\n", earths[j].x, earths[j].y);
                invasion_probability++;
                break;
            }
        }
        if (j == NUM_EARTHS) {
            continue;
        }
    }

    double probability_percentage = (double)invasion_probability / NUM_ALIENS * 100.0;
    printf("The invasion probability is %.2f%%.\n", probability_percentage);

    return 0;
}