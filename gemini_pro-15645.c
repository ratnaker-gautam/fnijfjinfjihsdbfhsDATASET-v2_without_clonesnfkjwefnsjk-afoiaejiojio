//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAP_WIDTH 28
#define MAP_HEIGHT 31

struct PacMan {
    int x;
    int y;
    int direction;
    int lives;
    int score;
};

struct Ghost {
    int x;
    int y;
    int direction;
    int speed;
};

char map[MAP_HEIGHT][MAP_WIDTH] = {
    "########################################",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "########################################",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#               o  o  o               #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "#            @@@@@      @@@@@          #",
    "#                                      #",
    "#                                      #",
    "#                                      #",
    "########################################"
};

struct PacMan pacMan = {14, 23, 0, 3, 0};
struct Ghost ghost1 = {12, 14, 0, 1};
struct Ghost ghost2 = {16, 14, 0, 1};

void drawMap() {
    for (int i = 0; i < MAP_HEIGHT; i++) {
        for (int j = 0; j < MAP_WIDTH; j++) {
            printf("%c", map[i][j]);
        }
        printf("\n");
    }
}

void movePacMan() {
    int nextX = pacMan.x + pacMan.direction;
    int nextY = pacMan.y;

    if (nextX < 0 || nextX >= MAP_WIDTH || map[nextY][nextX] == '#') {
        pacMan.direction *= -1;
        nextX = pacMan.x + pacMan.direction;
    }

    if (map[nextY][nextX] == 'o') {
        pacMan.score++;
        map[nextY][nextX] = ' ';
    }

    pacMan.x = nextX;
    pacMan.y = nextY;
}

void moveGhost(struct Ghost *ghost) {
    int directions[4] = {-1, 0, 1, 0};
    int nextX = ghost->x + directions[ghost->direction];
    int nextY = ghost->y;

    if (nextX < 0 || nextX >= MAP_WIDTH || map[nextY][nextX] == '#') {
        ghost->direction = rand() % 4;
        nextX = ghost->x + directions[ghost->direction];
    }

    ghost->x = nextX;
    ghost->y = nextY;
}

int main() {
    srand(time(NULL));

    while (pacMan.lives > 0) {
        drawMap();
        printf("Score: %d\n", pacMan.score);
        printf("Lives: %d\n", pacMan.lives);

        movePacMan();
        moveGhost(&ghost1);
        moveGhost(&ghost2);

        if (pacMan.x == ghost1.x && pacMan.y == ghost1.y) {
            pacMan.lives--;
        }

        if (pacMan.x == ghost2.x && pacMan.y == ghost2.y) {
            pacMan.lives--;
        }

        if (pacMan.score == 240) {
            printf("You win!\n");
            break;
        }

        getchar();
    }

    if (pacMan.lives == 0) {
        printf("Game over!\n");
    }

    return 0;
}