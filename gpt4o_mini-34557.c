//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOST 'G'
#define PACMAN 'P'
#define EMPTY ' '
#define FOOD '.'

typedef struct {
    int x, y;
} Entity;

Entity pacman;
Entity ghost;
char map[HEIGHT][WIDTH];
int score = 0;
int gameRunning = 1;

void initializeGame() {
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100);

    pacman.x = HEIGHT / 2;
    pacman.y = WIDTH / 2;
    ghost.x = rand() % HEIGHT;
    ghost.y = rand() % WIDTH;

    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (rand() % 5 == 0)
                map[i][j] = FOOD; // Generate food randomly
            else
                map[i][j] = EMPTY;
        }
    }
    map[ghost.x][ghost.y] = GHOST;
}

void drawMap() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman.x && j == pacman.y) {
                mvaddch(i, j, PACMAN);
            } else {
                mvaddch(i, j, map[i][j]);
            }
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", score);
    refresh();
}

void updateGhost() {
    if (rand() % 2 == 0) {
        ghost.x += (rand() % 2 == 0) ? 1 : -1;
        ghost.x = (ghost.x + HEIGHT) % HEIGHT; // Wrap around
    } else {
        ghost.y += (rand() % 2 == 0) ? 1 : -1;
        ghost.y = (ghost.y + WIDTH) % WIDTH; // Wrap around
    }
    if (pacman.x == ghost.x && pacman.y == ghost.y) {
        gameRunning = 0; // Game over
    }
}

void processInput() {
    int ch = getch();
    switch (ch) {
        case KEY_UP:
            pacman.x = (pacman.x - 1 + HEIGHT) % HEIGHT;
            break;
        case KEY_DOWN:
            pacman.x = (pacman.x + 1) % HEIGHT;
            break;
        case KEY_LEFT:
            pacman.y = (pacman.y - 1 + WIDTH) % WIDTH;
            break;
        case KEY_RIGHT:
            pacman.y = (pacman.y + 1) % WIDTH;
            break;
    }
    if (map[pacman.x][pacman.y] == FOOD) {
        score++;
        map[pacman.x][pacman.y] = EMPTY; // Consume food
    }
}

int main() {
    srand(time(NULL));
    initializeGame();

    while (gameRunning) {
        updateGhost();
        processInput();
        drawMap();
    }

    endwin(); // End ncurses mode
    printf("Game Over! Your final score was: %d\n", score);
    return 0;
}