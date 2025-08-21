//Falcon-180B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ALIENS 1000
#define ALIEN_CHANCE 0.5

struct Alien {
    int x;
    int y;
    int speed;
    int direction;
};

void init_aliens(struct Alien aliens[MAX_ALIENS]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        aliens[i].x = rand() % 50;
        aliens[i].y = rand() % 50;
        aliens[i].speed = rand() % 10 + 1;
        aliens[i].direction = rand() % 4;
    }
}

void move_aliens(struct Alien aliens[MAX_ALIENS]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        if (aliens[i].direction == 0) {
            aliens[i].y -= aliens[i].speed;
        } else if (aliens[i].direction == 1) {
            aliens[i].x += aliens[i].speed;
        } else if (aliens[i].direction == 2) {
            aliens[i].y += aliens[i].speed;
        } else if (aliens[i].direction == 3) {
            aliens[i].x -= aliens[i].speed;
        }
    }
}

void print_aliens(struct Alien aliens[MAX_ALIENS]) {
    for (int i = 0; i < MAX_ALIENS; i++) {
        printf("Alien %d: (%d, %d)\n", i, aliens[i].x, aliens[i].y);
    }
}

int main() {
    srand(time(NULL));

    struct Alien aliens[MAX_ALIENS];
    init_aliens(aliens);

    int invasion_probability = 0;

    for (int i = 0; i < 100; i++) {
        move_aliens(aliens);

        for (int j = 0; j < MAX_ALIENS; j++) {
            if (aliens[j].x >= 49 && aliens[j].y >= 49) {
                invasion_probability++;
                printf("Invasion Probability: %d%%\n", invasion_probability);
            }
        }
    }

    return 0;
}