//Falcon2-11B DATASET v1.0 Category: Space Invaders Game Clone ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    char c;
} Ship;

typedef struct {
    int x;
    int y;
    int dx;
    int dy;
    char c;
    int score;
} Alien;

void move_ship(Ship* ship) {
    ship->x += ship->dx;
    ship->y += ship->dy;
}

void move_alien(Alien* alien) {
    alien->x += alien->dx;
    alien->y += alien->dy;
}

void draw_ship(Ship* ship) {
    printf("S");
    printf("hip");
    printf(" ");
    printf("%c", ship->c);
    printf("\n");
}

void draw_alien(Alien* alien) {
    printf("A");
    printf("li");
    printf("en");
    printf(" ");
    printf("%c", alien->c);
    printf(":");
    printf("%d", alien->score);
    printf("\n");
}

int main() {
    srand(time(NULL));

    Ship ship = {0, 20, 0, 0, 'S'};
    Alien alien = {40, 60, -1, 0, 'A', 0};

    while (1) {
        printf("Score: %d\n", alien.score);
        draw_ship(&ship);
        draw_alien(&alien);

        move_alien(&alien);

        if (alien.x < 0 || alien.x > 80 || alien.y < 0 || alien.y > 24) {
            alien.score = 0;
        }

        if (alien.y == 24) {
            alien.score++;
        }

        move_ship(&ship);

        if (ship.x < 0 || ship.x > 80 || ship.y < 0 || ship.y > 24) {
            exit(1);
        }
    }

    return 0;
}