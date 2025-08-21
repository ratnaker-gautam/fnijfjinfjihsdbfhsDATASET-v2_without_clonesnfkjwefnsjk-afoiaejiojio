//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define FOOD 'o'
#define PACMAN 'P'
#define GHOST 'G'
#define EMPTY ' '

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;
int score;

void initGame() {
    score = 0;
    pacman.x = HEIGHT / 2;
    pacman.y = WIDTH / 2;
    ghost.x = rand() % HEIGHT;
    ghost.y = rand() % WIDTH;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = EMPTY;
        }
    }
    grid[pacman.x][pacman.y] = PACMAN;
    grid[ghost.x][ghost.y] = GHOST;

    // Place food randomly
    for (int i = 0; i < 5; i++) {
        int foodX = rand() % HEIGHT;
        int foodY = rand() % WIDTH;
        if (grid[foodX][foodY] == EMPTY) {
            grid[foodX][foodY] = FOOD;
        }
    }
}

void drawGrid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int kbhit(void) {
    struct termios oldt, newt;
    tcgetattr(STDIN_FILENO, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSANOW, &newt);
    int ch = getchar();
    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    return ch;
}

void moveGhost() {
    int direction = rand() % 4;
    Position oldGhost = ghost;
    switch (direction) {
        case 0: if (ghost.x > 0) ghost.x--; break; // Up
        case 1: if (ghost.x < HEIGHT - 1) ghost.x++; break; // Down
        case 2: if (ghost.y > 0) ghost.y--; break; // Left
        case 3: if (ghost.y < WIDTH - 1) ghost.y++; break; // Right
    }

    if (ghost.x == pacman.x && ghost.y == pacman.y) {
        printf("Game Over! You were caught by a ghost!\n");
        exit(0);
    }

    grid[oldGhost.x][oldGhost.y] = EMPTY;
    grid[ghost.x][ghost.y] = GHOST;
}

void updateGame(int moveX, int moveY) {
    Position oldPacman = pacman;
    pacman.x += moveX;
    pacman.y += moveY;

    if (pacman.x < 0) pacman.x = 0;
    if (pacman.x >= HEIGHT) pacman.x = HEIGHT - 1;
    if (pacman.y < 0) pacman.y = 0;
    if (pacman.y >= WIDTH) pacman.y = WIDTH - 1;

    if (grid[pacman.x][pacman.y] == FOOD) {
        score++;
    }

    grid[oldPacman.x][oldPacman.y] = EMPTY;
    grid[pacman.x][pacman.y] = PACMAN;
}

int main() {
    srand(time(NULL));
    initGame();
    char input;

    while (1) {
        drawGrid();
        moveGhost();

        if (kbhit()) {
            input = getchar();
            switch (input) {
                case 'w': updateGame(-1, 0); break; // Up
                case 's': updateGame(1, 0); break; // Down
                case 'a': updateGame(0, -1); break; // Left
                case 'd': updateGame(0, 1); break; // Right
                case 'q': exit(0); // Quit
            }
        }

        usleep(200000); // Delay for smoother movement
    }

    return 0;
}