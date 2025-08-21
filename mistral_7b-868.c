//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>
#include <string.h>

#define ALIEN_SHAPES 5
#define PLANET_COUNT 10
#define MIN_DISTANCE 50
#define MAX_DISTANCE 200

typedef struct {
    int x, y;
    int shape;
} Alien;

void generate_aliens(Alien aliens[PLANET_COUNT][ALIEN_SHAPES]);
void print_aliens(Alien aliens[PLANET_COUNT][ALIEN_SHAPES]);
int calculate_invasion_probability(Alien aliens[PLANET_COUNT][ALIEN_SHAPES]);

int main() {
    Alien aliens[PLANET_COUNT][ALIEN_SHAPES];
    srand(time(NULL));

    generate_aliens(aliens);
    print_aliens(aliens);
    printf("Invasion probability: %d%%\n", calculate_invasion_probability(aliens));

    return 0;
}

void generate_aliens(Alien aliens[PLANET_COUNT][ALIEN_SHAPES]) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        for (int j = 0; j < ALIEN_SHAPES; j++) {
            aliens[i][j].x = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
            aliens[i][j].y = rand() % (MAX_DISTANCE - MIN_DISTANCE + 1) + MIN_DISTANCE;
            aliens[i][j].shape = rand() % 3 + 1;
        }
    }
}

void print_aliens(Alien aliens[PLANET_COUNT][ALIEN_SHAPES]) {
    for (int i = 0; i < PLANET_COUNT; i++) {
        printf("Planet %d:\n", i + 1);
        for (int j = 0; j < ALIEN_SHAPES; j++) {
            printf("Shape %d: (%d, %d)\n", j + 1, aliens[i][j].x, aliens[i][j].y);
        }
        printf("\n");
    }
}

int calculate_invasion_probability(Alien aliens[PLANET_COUNT][ALIEN_SHAPES]) {
    int invasion_count = 0;
    int total_aliens = PLANET_COUNT * ALIEN_SHAPES;

    for (int i = 0; i < PLANET_COUNT; i++) {
        for (int j = 0; j < ALIEN_SHAPES; j++) {
            if (aliens[i][j].shape > 2) {
                invasion_count++;
            }
        }
    }

    return (int)(100.0 * invasion_count / total_aliens);
}