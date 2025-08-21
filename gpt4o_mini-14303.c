//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <time.h>
#include <termios.h>
#include <fcntl.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define EMPTY ' '
#define FOOD '.'

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;

void initGame() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                grid[i][j] = '#'; // walls
            } else {
                grid[i][j] = (rand() % 5 == 0) ? FOOD : EMPTY; // food
            }
        }
    }
    pacman.x = WIDTH / 2;
    pacman.y = HEIGHT / 2;
    ghost.x = rand() % (WIDTH - 2) + 1;
    ghost.y = rand() % (HEIGHT - 2) + 1;
}

void draw() {
    system("clear");
    grid[pacman.y][pacman.x] = PACMAN;
    grid[ghost.y][ghost.x] = GHOST;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            putchar(grid[i][j]);
        }
        putchar('\n');
    }

    grid[pacman.y][pacman.x] = EMPTY; // clear pacman for next draw
    grid[ghost.y][ghost.x] = EMPTY;   // clear ghost for next draw
}

int kbhit(void) {
    struct termios oldt, newt;
    int oldf;

    tcgetattr(0, &oldt);
    newt = oldt;
    newt.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(0, TCSANOW, &newt);
    oldf = fcntl(0, F_GETFL, 0);
    fcntl(0, F_SETFL, oldf | O_NONBLOCK);

    int ch = getchar();

    tcsetattr(0, TCSANOW, &oldt);
    fcntl(0, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

void moveGhost() {
    int direction = rand() % 4;
    switch (direction) {
        case 0: ghost.y = (ghost.y > 1) ? ghost.y - 1 : ghost.y; break; // Up
        case 1: ghost.y = (ghost.y < HEIGHT - 2) ? ghost.y + 1 : ghost.y; break; // Down
        case 2: ghost.x = (ghost.x > 1) ? ghost.x - 1 : ghost.x; break; // Left
        case 3: ghost.x = (ghost.x < WIDTH - 2) ? ghost.x + 1 : ghost.x; break; // Right
    }
}

void update() {
    if (kbhit()) {
        char ch = getchar();
        switch (ch) {
            case 'w': pacman.y = (pacman.y > 1) ? pacman.y - 1 : pacman.y; break; // Up
            case 's': pacman.y = (pacman.y < HEIGHT - 2) ? pacman.y + 1 : pacman.y; break; // Down
            case 'a': pacman.x = (pacman.x > 1) ? pacman.x - 1 : pacman.x; break; // Left
            case 'd': pacman.x = (pacman.x < WIDTH - 2) ? pacman.x + 1 : pacman.x; break; // Right
        }
    }
    moveGhost();
}

int main() {
    srand(time(NULL));
    initGame();

    while (1) {
        draw();
        update();
        usleep(300000); // Sleep for 300ms
    }
    return 0;
}