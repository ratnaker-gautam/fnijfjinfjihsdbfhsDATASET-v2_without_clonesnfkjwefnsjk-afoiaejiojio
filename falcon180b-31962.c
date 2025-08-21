//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISTANCE 1000
#define NUM_ALIENS 100
#define PLANET_RADIUS 6371 // in km

struct alien {
    int x, y;
    int speed;
};

void init_aliens(struct alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % MAX_DISTANCE;
        aliens[i].y = rand() % MAX_DISTANCE;
        aliens[i].speed = rand() % 100 + 1;
    }
}

int is_planet_hit(struct alien aliens[], int num_aliens, int x, int y) {
    for (int i = 0; i < num_aliens; i++) {
        if (aliens[i].x == x && aliens[i].y == y) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));

    struct alien aliens[NUM_ALIENS];
    init_aliens(aliens);

    int planet_x = rand() % MAX_DISTANCE;
    int planet_y = rand() % MAX_DISTANCE;

    int num_hits = 0;

    for (int i = 0; i < 1000; i++) {
        for (int j = 0; j < NUM_ALIENS; j++) {
            int dx = aliens[j].x - planet_x;
            int dy = aliens[j].y - planet_y;
            int distance = sqrt(dx * dx + dy * dy);

            if (distance <= PLANET_RADIUS) {
                num_hits++;
            }
        }

        for (int j = 0; j < NUM_ALIENS; j++) {
            aliens[j].x += aliens[j].speed;
            aliens[j].y += aliens[j].speed;

            if (aliens[j].x >= MAX_DISTANCE) {
                aliens[j].x = 0;
            } else if (aliens[j].x < 0) {
                aliens[j].x = MAX_DISTANCE;
            }

            if (aliens[j].y >= MAX_DISTANCE) {
                aliens[j].y = 0;
            } else if (aliens[j].y < 0) {
                aliens[j].y = MAX_DISTANCE;
            }
        }
    }

    printf("The probability of an alien invasion hitting the planet is %d%%\n", num_hits * 100 / (1000 * NUM_ALIENS));

    return 0;
}