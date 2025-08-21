//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: brave
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_DISTANCE 10000
#define MAX_SPEED 1000
#define MIN_SPEED 1
#define NUM_ALIENS 1000
#define NUM_SIMULATIONS 10000

typedef struct {
    int x;
    int y;
    int speed;
} Alien;

void init_aliens(Alien aliens[], int num_aliens) {
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].x = rand() % MAX_DISTANCE;
        aliens[i].y = rand() % MAX_DISTANCE;
        aliens[i].speed = rand() % (MAX_SPEED - MIN_SPEED + 1) + MIN_SPEED;
    }
}

int calculate_distance(int x1, int y1, int x2, int y2) {
    return sqrt(pow(x2 - x1, 2) + pow(y2 - y1, 2));
}

int main() {
    srand(time(NULL));

    Alien aliens[NUM_ALIENS];
    init_aliens(aliens, NUM_ALIENS);

    int num_invaders = 0;

    for (int i = 0; i < NUM_SIMULATIONS; i++) {
        int earth_x = rand() % MAX_DISTANCE;
        int earth_y = rand() % MAX_DISTANCE;

        for (int j = 0; j < NUM_ALIENS; j++) {
            int alien_x = aliens[j].x;
            int alien_y = aliens[j].y;

            int distance = calculate_distance(earth_x, earth_y, alien_x, alien_y);

            if (distance <= MAX_DISTANCE) {
                num_invaders++;
                break;
            }
        }
    }

    float invasion_probability = ((float) num_invaders / NUM_SIMULATIONS) * 100;

    printf("The probability of an alien invasion is %.2f%%\n", invasion_probability);

    return 0;
}