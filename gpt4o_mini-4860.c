//GPT-4o-mini DATASET v1.0 Category: Game of Life ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <termios.h>
#include <fcntl.h>
#include <string.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIVE 'O'
#define DEAD '.'

char grid[HEIGHT][WIDTH];
char nextGrid[HEIGHT][WIDTH];

void initGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x] = (rand() % 2) ? ALIVE : DEAD;
        }
    }
}

void displayGrid() {
    system("clear");
    printf("=== Cyberpunk Life Simulation ===\n");
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            putchar(grid[y][x]);
        }
        putchar('\n');
    }
}

int countNeighbors(int x, int y) {
    int count = 0;
    for (int j = -1; j <= 1; j++) {
        for (int i = -1; i <= 1; i++) {
            if (i == 0 && j == 0) continue; // Current cell
            int nx = (x + i + WIDTH) % WIDTH;
            int ny = (y + j + HEIGHT) % HEIGHT;
            if (grid[ny][nx] == ALIVE) {
                count++;
            }
        }
    }
    return count;
}

void updateGrid() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            int neighbors = countNeighbors(x, y);
            if (grid[y][x] == ALIVE) {
                nextGrid[y][x] = (neighbors == 2 || neighbors == 3) ? ALIVE : DEAD;
            } else {
                nextGrid[y][x] = (neighbors == 3) ? ALIVE : DEAD;
            }
        }
    }

    // Copy nextGrid to grid
    memcpy(grid, nextGrid, sizeof(grid));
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

    int ch = getchar();

    tcsetattr(STDIN_FILENO, TCSANOW, &oldt);
    fcntl(STDIN_FILENO, F_SETFL, oldf);

    if(ch != EOF) {
        ungetc(ch, stdin);
        return 1;
    }

    return 0;
}

int main() {
    srand(time(NULL));
    initGrid();

    while (1) {
        displayGrid();
        updateGrid();
        usleep(100000);

        if (kbhit()) {
            char c = getchar();
            if (c == 'q') break; // Quit on 'q'
        }
    }

    printf("Terminating Cyberpunk Simulation...\n");
    return 0;
}