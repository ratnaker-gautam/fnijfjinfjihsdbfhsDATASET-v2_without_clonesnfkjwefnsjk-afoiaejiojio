//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: expert-level
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define DOT '.'
#define WALL '#'
#define EMPTY ' '

typedef struct {
    int x, y;
} Position;

char grid[HEIGHT][WIDTH];
Position pacman;
Position ghost;

void setup();
void draw();
void input();
void logic();
int kbhit();

int main() {
    setup();

    while (1) {
        draw();
        input();
        logic();
        usleep(100000); // Control game speed
    }

    return 0;
}

void setup() {
    // Initialize grid with walls and dots
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == 0 || x == WIDTH - 1 || y == 0 || y == HEIGHT - 1) {
                grid[y][x] = WALL;
            } else {
                grid[y][x] = DOT;
            }
        }
    }
    // Place Pac-Man and ghost in the grid
    pacman.x = 1; pacman.y = 1;
    ghost.x = WIDTH - 2; ghost.y = HEIGHT - 2;
    grid[pacman.y][pacman.x] = PACMAN;
    grid[ghost.y][ghost.x] = GHOST;
}

void draw() {
    system("clear"); // Clear terminal
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
    printf("Use WASD to move Pac-Man. Collect dots and avoid the ghost!\n");
}

void input() {
    if (kbhit()) {
        char ch = getchar();
        grid[pacman.y][pacman.x] = EMPTY; // Clear previous position
        if (ch == 'w' && grid[pacman.y - 1][pacman.x] != WALL) {
            pacman.y--;
        } else if (ch == 's' && grid[pacman.y + 1][pacman.x] != WALL) {
            pacman.y++;
        } else if (ch == 'a' && grid[pacman.y][pacman.x - 1] != WALL) {
            pacman.x--;
        } else if (ch == 'd' && grid[pacman.y][pacman.x + 1] != WALL) {
            pacman.x++;
        }
        if (grid[pacman.y][pacman.x] == DOT) {
            grid[pacman.y][pacman.x] = PACMAN; // Collect dot
        }
        grid[pacman.y][pacman.x] = PACMAN; // Set new position
    }
}

void logic() {
    // Move the ghost towards Pac-Man
    if (ghost.y < pacman.y && grid[ghost.y + 1][ghost.x] != WALL) {
        grid[ghost.y][ghost.x] = EMPTY; // Clear previous position
        ghost.y++;
    } else if (ghost.y > pacman.y && grid[ghost.y - 1][ghost.x] != WALL) {
        grid[ghost.y][ghost.x] = EMPTY;
        ghost.y--;
    }
    if (ghost.x < pacman.x && grid[ghost.y][ghost.x + 1] != WALL) {
        grid[ghost.y][ghost.x] = EMPTY;
        ghost.x++;
    } else if (ghost.x > pacman.x && grid[ghost.y][ghost.x - 1] != WALL) {
        grid[ghost.y][ghost.x] = EMPTY;
        ghost.x--;
    }

    // Update ghost position on grid
    grid[ghost.y][ghost.x] = GHOST;

    // Check collision
    if (pacman.x == ghost.x && pacman.y == ghost.y) {
        printf("Game Over! You were caught by the ghost.\n");
        exit(0);
    }
}

int kbhit() {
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