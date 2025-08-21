//GEMINI-pro DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ada Lovelace
// Ada Lovelace style Pac-Man Game Clone
// (c) 2023, Dr. Thomas Markham

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 28
#define HEIGHT 31
#define PACMAN 'O'
#define WALL 'X'
#define FOOD '.'
#define GHOST 'G'

char board[HEIGHT][WIDTH];
int pac_x, pac_y;
int ghosts[4][2];
int score;
int lives;

void initBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = WALL;
            } else {
                board[i][j] = FOOD;
            }
        }
    }
    board[1][1] = PACMAN;
    for (int i = 0; i < 4; i++) {
        ghosts[i][0] = rand() % (WIDTH - 2) + 1;
        ghosts[i][1] = rand() % (HEIGHT - 2) + 1;
    }
    score = 0;
    lives = 3;
}

void printBoard() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", board[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
    printf("Lives: %d\n", lives);
}

void movePacman(int dx, int dy) {
    if (board[pac_y + dy][pac_x + dx] != WALL) {
        board[pac_y][pac_x] = FOOD;
        pac_x += dx;
        pac_y += dy;
        board[pac_y][pac_x] = PACMAN;
        if (board[pac_y][pac_x] == FOOD) {
            score++;
        }
    }
}

void moveGhosts() {
    for (int i = 0; i < 4; i++) {
        int dx = rand() % 3 - 1;
        int dy = rand() % 3 - 1;
        if (board[ghosts[i][1] + dy][ghosts[i][0] + dx] != WALL) {
            board[ghosts[i][1]][ghosts[i][0]] = FOOD;
            ghosts[i][0] += dx;
            ghosts[i][1] += dy;
            board[ghosts[i][1]][ghosts[i][0]] = GHOST;
        }
    }
}

int checkCollisions() {
    for (int i = 0; i < 4; i++) {
        if (pac_x == ghosts[i][0] && pac_y == ghosts[i][1]) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    initBoard();
    while (lives > 0 && score < WIDTH * HEIGHT - 5) {
        printBoard();
        char c = getchar();
        switch (c) {
            case 'w':
                movePacman(0, -1);
                break;
            case 'a':
                movePacman(-1, 0);
                break;
            case 's':
                movePacman(0, 1);
                break;
            case 'd':
                movePacman(1, 0);
                break;
        }
        moveGhosts();
        if (checkCollisions()) {
            lives--;
            initBoard();
        }
    }
    printBoard();
    if (lives == 0) {
        printf("Game over!\n");
    } else {
        printf("You win!\n");
    }
    return 0;
}