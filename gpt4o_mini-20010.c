//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 10
#define HEIGHT 10
#define GHOST_COUNT 1
#define FOOD_COUNT 5

char grid[HEIGHT][WIDTH];
int pacX, pacY;
int ghostX[GHOST_COUNT], ghostY[GHOST_COUNT];
int score = 0;

void initializeGrid() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            grid[i][j] = ' ';
        }
    }
    for (int i = 0; i < FOOD_COUNT; i++) {
        int foodX = rand() % WIDTH;
        int foodY = rand() % HEIGHT;
        grid[foodY][foodX] = '.';
    }
}

void placePacMan() {
    pacX = rand() % WIDTH;
    pacY = rand() % HEIGHT;
    grid[pacY][pacX] = 'P';
}

void placeGhost() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        ghostX[i] = rand() % WIDTH;
        ghostY[i] = rand() % HEIGHT;
        grid[ghostY[i]][ghostX[i]] = 'G';
    }
}

void printGrid() {
    system("clear");
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }
    printf("Score: %d\n", score);
}

int kbhit() {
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
    return (c != EOF) ? c : -1;
}

void moveGhost() {
    for (int i = 0; i < GHOST_COUNT; i++) {
        grid[ghostY[i]][ghostX[i]] = ' ';
        ghostX[i] = (ghostX[i] + (rand() % 3 - 1 + WIDTH)) % WIDTH;
        ghostY[i] = (ghostY[i] + (rand() % 3 - 1 + HEIGHT)) % HEIGHT;
        grid[ghostY[i]][ghostX[i]] = 'G';
    }
}

void movePacMan(int dx, int dy) {
    grid[pacY][pacX] = ' ';
    pacX = (pacX + dx + WIDTH) % WIDTH;
    pacY = (pacY + dy + HEIGHT) % HEIGHT;
    if (grid[pacY][pacX] == '.') {
        score++;
    }
    grid[pacY][pacX] = 'P';
}

int main() {
    srand(time(NULL));
    initializeGrid();
    placePacMan();
    placeGhost();

    while (1) {
        printGrid();
        if (kbhit()) {
            char c = getchar();
            switch (c) {
                case 'w': movePacMan(0, -1); break;
                case 's': movePacMan(0, 1); break;
                case 'a': movePacMan(-1, 0); break;
                case 'd': movePacMan(1, 0); break;
                case 'q': exit(0);
            }
        }
        moveGhost();
        usleep(200000);
    }
    return 0;
}