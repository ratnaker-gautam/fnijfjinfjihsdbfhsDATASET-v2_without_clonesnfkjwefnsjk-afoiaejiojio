//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <stdbool.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 4
#define PACMAN 'P'
#define GHOST 'G'
#define WALL '#'
#define FOOD '.'
#define EMPTY ' '

char grid[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int ghostX[NUM_GHOSTS], ghostY[NUM_GHOSTS];
int score = 0;
bool gameOver = false;

void initGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if ((x == 0 || x == WIDTH - 1) || (y == 0 || y == HEIGHT - 1)) {
                grid[y][x] = WALL;
            } else {
                grid[y][x] = FOOD;
            }
        }
    }
    
    // Place Pac-Man
    pacmanX = 1;
    pacmanY = 1;
    grid[pacmanY][pacmanX] = PACMAN;

    // Place ghosts randomly
    srand(time(0));
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghostX[i] = rand() % (WIDTH - 2) + 1;
        ghostY[i] = rand() % (HEIGHT - 2) + 1;
        grid[ghostY[i]][ghostX[i]] = GHOST;
    }
}

void printGrid() {
    system("clear");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            printf("%c", grid[y][x]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    int c = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    if(c != EOF) {
        ungetc(c, stdin);
        return 1;
    }
    return 0;
}

void moveGhosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        // Move ghost randomly
        int direction = rand() % 4;
        int newX = ghostX[i], newY = ghostY[i];

        switch (direction) {
            case 0: newX++; break; // move right
            case 1: newX--; break; // move left
            case 2: newY++; break; // move down
            case 3: newY--; break; // move up
        }

        // Boundary check
        if (grid[newY][newX] != WALL && grid[newY][newX] != GHOST) {
            grid[ghostY[i]][ghostX[i]] = EMPTY; // Clear old position
            ghostX[i] = newX;
            ghostY[i] = newY;
            grid[ghostY[i]][ghostX[i]] = GHOST; // New position
        }
    }
}

void movePacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;

    if (grid[newY][newX] != WALL) {
        if (grid[newY][newX] == FOOD) {
            score++;
        }
        grid[pacmanY][pacmanX] = EMPTY; // Clear old position
        pacmanX = newX;
        pacmanY = newY;
        grid[pacmanY][pacmanX] = PACMAN; // New position
    }
}

void checkCollision() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        if (pacmanX == ghostX[i] && pacmanY == ghostY[i]) {
            gameOver = true;
        }
    }
}

int main() {
    initGrid();
    
    while (!gameOver) {
        printGrid();
        
        if (kbhit()) {
            char c = getchar();
            switch (c) {
                case 'w': movePacman(0, -1); break; // up
                case 's': movePacman(0, 1); break; // down
                case 'a': movePacman(-1, 0); break; // left
                case 'd': movePacman(1, 0); break; // right
            }
        }

        moveGhosts();
        checkCollision();
        usleep(200000); // Sleep for 200ms
    }

    printf("Game Over! Final Score: %d\n", score);
    return 0;
}