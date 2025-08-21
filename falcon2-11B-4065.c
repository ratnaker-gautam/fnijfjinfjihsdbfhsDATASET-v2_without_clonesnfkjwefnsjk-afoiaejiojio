//Falcon2-11B DATASET v1.0 Category: Game ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SCREEN_WIDTH 80
#define SCREEN_HEIGHT 24
#define NUM_SPACESHIPS 2

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int health;
} Spaceship;

void initSpaceship(Spaceship *s) {
    s->x = rand() % SCREEN_WIDTH;
    s->y = rand() % SCREEN_HEIGHT;
    s->dx = 0;
    s->dy = 0;
    s->health = 100;
}

void updateSpaceship(Spaceship *s, int direction) {
    s->x += s->dx;
    s->y += s->dy;
    if (direction == 1) {
        s->dx += 1;
        s->dy += 0;
    }
    if (direction == 2) {
        s->dx += 0;
        s->dy += 1;
    }
    if (direction == 3) {
        s->dx -= 1;
        s->dy += 0;
    }
    if (direction == 4) {
        s->dx -= 0;
        s->dy += 1;
    }
}

void gameLoop(Spaceship ships[NUM_SPACESHIPS]) {
    int i;
    for (i = 0; i < NUM_SPACESHIPS; i++) {
        updateSpaceship(&ships[i], rand() % 4);
        printf("%d\n", ships[i].health);
        sleep(0.5);
    }
}

void keyboardInput(Spaceship *s) {
    int direction = 0;
    while (1) {
        direction = getch();
        if (direction == 'w') {
            direction = 1;
        } else if (direction == 'a') {
            direction = 2;
        } else if (direction =='s') {
            direction = 3;
        } else if (direction == 'd') {
            direction = 4;
        }
        updateSpaceship(s, direction);
    }
}

int main() {
    Spaceship ships[NUM_SPACESHIPS];
    int i;
    for (i = 0; i < NUM_SPACESHIPS; i++) {
        initSpaceship(&ships[i]);
    }
    while (1) {
        gameLoop(ships);
        keyboardInput(ships);
    }
    return 0;
}