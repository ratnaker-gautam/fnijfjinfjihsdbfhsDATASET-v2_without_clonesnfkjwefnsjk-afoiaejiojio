//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define MAX_ATTACKS 100

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point location;
    int strength;
} Alien;

Alien aliens[MAX_ALIENS];
int num_aliens;

Point random_point(int min_x, int max_x, int min_y, int max_y) {
    return (Point) {rand() % (max_x - min_x + 1) + min_x, rand() % (max_y - min_y + 1) + min_y};
}

void init_aliens() {
    srand(time(NULL));
    num_aliens = rand() % MAX_ALIENS + 1;
    for (int i = 0; i < num_aliens; i++) {
        aliens[i].location = random_point(0, 100, 0, 100);
        aliens[i].strength = rand() % 101;
    }
}

int attack_alien(Alien* alien, int attack_strength) {
    if (attack_strength >= alien->strength) {
        return 1;
    }
    return 0;
}

int main() {
    init_aliens();

    int num_attacks = rand() % MAX_ATTACKS + 1;
    for (int i = 0; i < num_attacks; i++) {
        int attack_strength = rand() % 101;
        int num_kills = 0;
        for (int j = 0; j < num_aliens; j++) {
            if (attack_alien(&aliens[j], attack_strength)) {
                num_kills++;
            }
        }
        printf("Attack #%d killed %d aliens\n", i+1, num_kills);
    }

    return 0;
}