//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST_COUNT 1
#define WALL '#'
#define EMPTY ' '
#define PACMAN 'P'
#define GHOST 'G'
#define FOOD '.'

typedef struct {
    int x, y;
} Position;

char board[HEIGHT][WIDTH];
Position pacman;
Position ghosts[GHOST_COUNT];

void initGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = WALL;
            } else {
                board[i][j] = (rand() % 5 == 0) ? FOOD : EMPTY; // Randomly place food
            }
        }
    }
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
    }
}

void drawBoard() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.y && j == pacman.x) {
                printf("%c", PACMAN);
            } else {
                int ghostHere = 0;
                for (int k = 0; k < GHOST_COUNT; k++) {
                    if (i == ghosts[k].y && j == ghosts[k].x) {
                        printf("%c", GHOST);
                        ghostHere = 1;
                        break;
                    }
                }
                if (!ghostHere) {
                    printf("%c", board[i][j]);
                }
            }
        }
        printf("\n");
    }
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;
    char ch;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    oldf = fcntl(STDIN_FILENO, F_GETFL, 0);
    fcntl(STDIN_FILENO, F_SETFL, oldf | O_NONBLOCK);
    if (read(STDIN_FILENO, &ch, 1) == 1) {
        tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
        fcntl(STDIN_FILENO, F_SETFL, oldf);
        return ch;
    }
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);
    return 0;
}

void moveGhosts() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        int direction = rand() % 4; // Random movement
        switch (direction) {
            case 0: ghosts[i].y--; break; // Up
            case 1: ghosts[i].y++; break; // Down
            case 2: ghosts[i].x--; break; // Left
            case 3: ghosts[i].x++; break; // Right
        }
        // Boundary check
        if (ghosts[i].x < 1) ghosts[i].x = 1;
        if (ghosts[i].x >= WIDTH - 1) ghosts[i].x = WIDTH - 2;
        if (ghosts[i].y < 1) ghosts[i].y = 1;
        if (ghosts[i].y >= HEIGHT - 1) ghosts[i].y = HEIGHT - 2;
    }
}

void processInput(char input) {
    switch (input) {
        case 'w': pacman.y--; break; // Up
        case 's': pacman.y++; break; // Down
        case 'a': pacman.x--; break; // Left
        case 'd': pacman.x++; break; // Right
    }
    // Boundary check
    if (pacman.x < 1) pacman.x = 1;
    if (pacman.x >= WIDTH - 1) pacman.x = WIDTH - 2;
    if (pacman.y < 1) pacman.y = 1;
    if (pacman.y >= HEIGHT - 1) pacman.y = HEIGHT - 2;
}

int checkCollision() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        if (pacman.x == ghosts[i].x && pacman.y == ghosts[i].y) {
            return 1; // Collision detected
        }
    }
    return 0; // No collision
}

int main() {
    srand(time(NULL));
    initGame();
    
    while (1) {
        drawBoard();
        if (checkCollision()) {
            printf("Game Over! You were caught by a ghost.\n");
            break;
        }
        if (kbhit()) {
            char input = kbhit();
            processInput(input);
        }
        moveGhosts();
        usleep(100000); // Sleep to control speed
    }

    return 0;
}