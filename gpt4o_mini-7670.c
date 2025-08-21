//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define FOOD '.'
#define WALL '#'
#define EMPTY ' '

char field[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX, ghostY;
int score = 0;

void initField() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                field[y][x] = WALL;
            } else {
                field[y][x] = FOOD;
            }
        }
    }
    pacmanX = 1;
    pacmanY = 1;
    ghostX = WIDTH - 2;
    ghostY = HEIGHT - 2;
    field[pacmanY][pacmanX] = PACMAN;
    field[ghostY][ghostX] = GHOST;
}

void drawField() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c ", field[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int ch;
    int oldf;

    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);

    ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void movePacman(char direction) {
    int newX = pacmanX, newY = pacmanY;

    if (direction == 'w') newY--; // Up
    else if (direction == 's') newY++; // Down
    else if (direction == 'a') newX--; // Left
    else if (direction == 'd') newX++; // Right

    if (field[newY][newX] != WALL) {
        if (field[newY][newX] == FOOD) {
            score++;
        }

        field[pacmanY][pacmanX] = EMPTY; // Clear old position
        pacmanX = newX;
        pacmanY = newY;
        field[pacmanY][pacmanX] = PACMAN; // New position
    }
}

void moveGhost() {
    int moveX = (pacmanX > ghostX) ? 1 : (pacmanX < ghostX) ? -1 : 0;
    int moveY = (pacmanY > ghostY) ? 1 : (pacmanY < ghostY) ? -1 : 0;

    if (field[ghostY + moveY][ghostX + moveX] != WALL) {
        field[ghostY][ghostX] = EMPTY; // Clear old position
        ghostY += moveY;
        ghostX += moveX;
        field[ghostY][ghostX] = GHOST; // New position
    }
}

int main() {
    initField();

    while (1) {
        drawField();
        if (kbhit()) {
            char ch = getchar();
            if (ch == 'q') break; // Quit
            movePacman(ch);
        }
        moveGhost();
        usleep(200000); // Add delay
    }

    printf("Game Over! Your score: %d\n", score);
    return 0;
}