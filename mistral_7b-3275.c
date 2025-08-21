//MISTRAL-7B DATASET v1.0 Category: Alien Invasion Probability Calculator ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define STARS_IN_SKY 1000000
#define ALIEN_SHIPS 42

typedef struct {
    int x;
    int y;
} star_t;

star_t stars[STARS_IN_SKY];

void init_stars() {
    int i;
    for (i = 0; i < STARS_IN_SKY; i++) {
        stars[i].x = i % 10;
        stars[i].y = i / 10;
    }
}

int is_alien_nearby(int x, int y) {
    int i;
    for (i = 0; i < ALIEN_SHIPS; i++) {
        if (stars[i].x == x && stars[i].y == y) {
            return 1;
        }
    }
    return 0;
}

int main() {
    int invasion_probability = 0;
    int i, j;
    srand(time(NULL));

    init_stars();

    for (i = 0; i < 10; i++) {
        int x = rand() % 10;
        int y = rand() % 10;

        if (is_alien_nearby(x, y)) {
            invasion_probability++;
        }
    }

    if (invasion_probability > 0) {
        printf("Oh noes! Aliens are invading us! The probability is %d%%.\n", (int)(invasion_probability * 100 / 10));
    } else {
        printf("Phew, no aliens in sight.\n");
    }

    return 0;
}