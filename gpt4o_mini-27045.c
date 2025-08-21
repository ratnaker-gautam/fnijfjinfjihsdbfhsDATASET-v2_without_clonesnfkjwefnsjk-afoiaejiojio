//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define EMPTY ' '
#define WALL '#'
#define PLAYER '@'
#define GHOST 'G'
#define DOT '.'

char maze[HEIGHT][WIDTH + 1] = {
    "####################",
    "#......#..........#",
    "#.####.###.######.#",
    "#.####.###.######.#",
    "#.................#",
    "###.#####.#########",
    "###..............#",
    "##################.",
    "#......#..........#",
    "####################"
};

int playerX = 1, playerY = 1;
int ghostX = 2, ghostY = 1;
int score = 0;

void display() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        printf("%s\n", maze[y]);
    }
    printf("Score: %d\n", score);
}

void updatePlayerPosition(int newX, int newY) {
    if (maze[newY][newX] != WALL) {
        if (maze[newY][newX] == DOT) {
            score++;
        }
        maze[playerY][playerX] = EMPTY;
        playerX = newX;
        playerY = newY;
        maze[playerY][playerX] = PLAYER;
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int c = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }

    return 0;
}

void moveGhost() {
    int direction = rand() % 4; // Random movement for Ghost
    int newX = ghostX, newY = ghostY;

    switch(direction) {
        case 0: newX++; break; // Move right
        case 1: newX--; break; // Move left
        case 2: newY++; break; // Move down
        case 3: newY--; break; // Move up
    }

    if (maze[newY][newX] != WALL) {
        ghostX = newX;
        ghostY = newY;
    }
}

int checkCollision() {
    return playerX == ghostX && playerY == ghostY;
}

int main() {
    maze[playerY][playerX] = PLAYER;
    maze[ghostY][ghostX] = GHOST;

    while (1) {
        display();

        // Check for player input
        if (kbhit()) {
            char input = getchar();
            switch (input) {
                case 'w': updatePlayerPosition(playerX, playerY - 1); break;
                case 's': updatePlayerPosition(playerX, playerY + 1); break;
                case 'a': updatePlayerPosition(playerX - 1, playerY); break;
                case 'd': updatePlayerPosition(playerX + 1, playerY); break;
                case 'q': exit(0); // quit
            }
        }

        moveGhost();
        if (checkCollision()) {
            printf("Game Over! Final Score: %d\n", score);
            break;
        }

        usleep(200000); // Sleep for 200ms
    }

    return 0;
}