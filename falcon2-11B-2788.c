//Falcon2-11B DATASET v1.0 Category: Procedural Space Adventure ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
} asteroid;

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    int speed;
} spaceship;

void initAsteroids(asteroid asteroids[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        asteroids[i].x = rand() % 800;
        asteroids[i].y = rand() % 600;
        asteroids[i].dx = rand() % 4 - 2;
        asteroids[i].dy = rand() % 4 - 2;
    }
}

void initSpaceship(spaceship *spaceship) {
    spaceship->x = 400;
    spaceship->y = 300;
    spaceship->dx = 0;
    spaceship->dy = 0;
    spaceship->speed = 5;
}

void moveSpaceship(spaceship *spaceship) {
    spaceship->x += spaceship->dx;
    spaceship->y += spaceship->dy;
}

void moveAsteroids(asteroid asteroids[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        asteroids[i].x += asteroids[i].dx;
        asteroids[i].y += asteroids[i].dy;
    }
}

void checkCollision(spaceship *spaceship, asteroid asteroids[], int size) {
    int i;
    for (i = 0; i < size; i++) {
        if (spaceship->x < asteroids[i].x && spaceship->x > asteroids[i].x - 10 &&
            spaceship->y < asteroids[i].y && spaceship->y > asteroids[i].y - 10) {
            printf("Collision detected!\n");
            return;
        }
    }
}

int main() {
    asteroid asteroids[10];
    initAsteroids(asteroids, 10);
    spaceship spaceship;
    initSpaceship(&spaceship);

    while (1) {
        printf("x: %d, y: %d\n", spaceship.x, spaceship.y);
        moveSpaceship(&spaceship);
        moveAsteroids(asteroids, 10);
        checkCollision(&spaceship, asteroids, 10);
    }

    return 0;
}