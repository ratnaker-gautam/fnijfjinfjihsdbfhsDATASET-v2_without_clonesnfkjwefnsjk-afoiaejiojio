//Gemma-7B DATASET v1.0 Category: Space Invaders Game Clone ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

#define MAX_WIDTH 50
#define MAX_HEIGHT 20

#define BULLET_SIZE 5
#define SHIP_SIZE 10

typedef struct Ship {
    int x;
    int y;
    int direction;
    int health;
} Ship;

typedef struct Bullet {
    int x;
    int y;
    int direction;
} Bullet;

Ship ships[MAX_WIDTH * MAX_HEIGHT];
Bullet bullets[MAX_WIDTH * MAX_HEIGHT];

void initializeShips() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        ships[i].x = -1;
        ships[i].y = -1;
        ships[i].direction = 0;
        ships[i].health = 0;
    }
}

void initializeBullets() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        bullets[i].x = -1;
        bullets[i].y = -1;
        bullets[i].direction = 0;
    }
}

void moveShips() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        switch (ships[i].direction) {
            case 0:
                ships[i].x++;
                break;
            case 1:
                ships[i].x--;
                break;
            case 2:
                ships[i].y++;
                break;
            case 3:
                ships[i].y--;
                break;
        }

        if (ships[i].x >= MAX_WIDTH - SHIP_SIZE || ships[i].x <= 0) {
            ships[i].direction = (ships[i].direction + 1) % 4;
        }

        if (ships[i].y >= MAX_HEIGHT - SHIP_SIZE || ships[i].y <= 0) {
            ships[i].direction = (ships[i].direction + 1) % 4;
        }
    }
}

void moveBullets() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        switch (bullets[i].direction) {
            case 0:
                bullets[i].x++;
                break;
            case 1:
                bullets[i].x--;
                break;
            case 2:
                bullets[i].y++;
                break;
            case 3:
                bullets[i].y--;
                break;
        }

        if (bullets[i].x >= MAX_WIDTH || bullets[i].x <= 0) {
            bullets[i].direction = (bullets[i].direction + 1) % 4;
        }

        if (bullets[i].y >= MAX_HEIGHT || bullets[i].y <= 0) {
            bullets[i].direction = (bullets[i].direction + 1) % 4;
        }
    }
}

void checkCollisions() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        for (int j = 0; j < MAX_WIDTH * MAX_HEIGHT; j++) {
            if (ships[i].x == bullets[j].x && ships[i].y == bullets[j].y) {
                ships[i].health--;
                bullets[j].x = -1;
                bullets[j].y = -1;
            }
        }
    }
}

void drawBoard() {
    for (int i = 0; i < MAX_WIDTH * MAX_HEIGHT; i++) {
        if (ships[i].health > 0) {
            printf("S");
        } else {
            printf("O");
        }
    }
    printf("\n");
}

int main() {
    initializeShips();
    initializeBullets();

    for (int i = 0; i < 10; i++) {
        moveShips();
        moveBullets();
        checkCollisions();
        drawBoard();
    }

    return 0;
}