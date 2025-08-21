//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: distributed
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>
#include <pthread.h>
#include <stdbool.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define WALL '#'
#define EMPTY ' '
#define GHOST 'G'
#define FOOD '.'

typedef struct {
    int x;
    int y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghosts[3];
int ghostCount = 3;
int score = 0;
bool gameRunning = true;

void initGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = WALL;
            } else {
                grid[i][j] = (rand() % 10 < 3) ? FOOD : EMPTY; // 30% food
            }
        }
    }

    // Place Pac-Man
    pacman.x = 1;
    pacman.y = 1;
    grid[pacman.y][pacman.x] = PACMAN;

    // Place ghosts
    for (int i = 0; i < ghostCount; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
        grid[ghosts[i].y][ghosts[i].x] = GHOST;
    }
}

void displayGrid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            printf("%c", grid[i][j]);
        }
        printf("\n");
    }
    printf("Score: %d\n", score);
}

int getch() {
    struct termios oldt, newt;
    int ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void *moveGhosts(void *arg) {
    while (gameRunning) {
        for (int i = 0; i < ghostCount; i++) {
            int direction = rand() % 4;
            int newX = ghosts[i].x;
            int newY = ghosts[i].y;

            switch (direction) {
                case 0: newX++; break; // right
                case 1: newX--; break; // left
                case 2: newY++; break; // down
                case 3: newY--; break; // up
            }

            if (grid[newY][newX] != WALL) {
                grid[ghosts[i].y][ghosts[i].x] = EMPTY; // Clear old position
                ghosts[i].x = newX;
                ghosts[i].y = newY;
                grid[newY][newX] = GHOST; // Update new position
            }
        }
        usleep(200000); // Move ghosts every 200ms
    }
    return NULL;
}

void *inputHandler(void *arg) {
    while (gameRunning) {
        char input = getch();
        if (input == 'q') {
            gameRunning = false;
            break;
        }

        int newX = pacman.x;
        int newY = pacman.y;

        switch (input) {
            case 'a': newX--; break; // move left
            case 'd': newX++; break; // move right
            case 'w': newY--; break; // move up
            case 's': newY++; break; // move down
        }

        if (grid[newY][newX] != WALL) {
            if (grid[newY][newX] == FOOD) {
                score++;
            }
            if (grid[newY][newX] == GHOST) {
                gameRunning = false; // Game over if hits ghost
            }
            grid[pacman.y][pacman.x] = EMPTY; // Clear old position
            pacman.x = newX;
            pacman.y = newY;
            grid[newY][newX] = PACMAN; // Update new position
        }
        
        displayGrid();
    }
    return NULL;
}

int main() {
    srand(time(NULL));
    initGrid();
    
    pthread_t ghostThread, inputThread;
    pthread_create(&ghostThread, NULL, moveGhosts, NULL);
    pthread_create(&inputThread, NULL, inputHandler, NULL);

    displayGrid();

    pthread_join(ghostThread, NULL);
    pthread_join(inputThread, NULL);

    printf("Game over! Final Score: %d\n", score);
    return 0;
}