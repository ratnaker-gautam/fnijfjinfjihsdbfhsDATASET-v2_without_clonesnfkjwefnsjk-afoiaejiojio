//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: imaginative
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 3

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Ghost;

char maze[HEIGHT][WIDTH] = {
    "###################",
    "#.....#.....#.....#",
    "#.###.#.###.#.###.#",
    "#...#.#...#.#...#.#",
    "###.#.#####.###.#.#",
    "#.....#.....#.....#",
    "#######.#####.#####",
    "#.......#.....#...",
    "###################",
};

Position pacman;
Ghost ghosts[GHOSTS];
int score = 0;
int gameRunning = 1;

void initialize() {
    pacman.x = 1;
    pacman.y = 1;
    
    for (int i = 0; i < GHOSTS; i++) {
        ghosts[i].pos.x = rand() % (WIDTH - 2) + 1;
        ghosts[i].pos.y = rand() % (HEIGHT - 2) + 1;
        ghosts[i].alive = 1;
    }
}

void draw() {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                addch('P'); // Draw Pac-Man
            } else {
                int ghostDrawn = 0;
                for (int i = 0; i < GHOSTS; i++) {
                    if (ghosts[i].alive && ghosts[i].pos.x == x && ghosts[i].pos.y == y) {
                        addch('G'); // Draw Ghost
                        ghostDrawn = 1;
                        break;
                    }
                }
                if (!ghostDrawn) {
                    addch(maze[y][x]); // Draw maze
                }
            }
        }
    }
    printw("Score: %d", score);
    refresh();
}

void moveGhosts() {
    for (int i = 0; i < GHOSTS; i++) {
        if (ghosts[i].alive) {
            int dir = rand() % 4;
            int newX = ghosts[i].pos.x;
            int newY = ghosts[i].pos.y;

            if (dir == 0 && maze[newY - 1][newX] != '#') // Up
                newY--;
            else if (dir == 1 && maze[newY + 1][newX] != '#') // Down
                newY++;
            else if (dir == 2 && maze[newY][newX - 1] != '#') // Left
                newX--;
            else if (dir == 3 && maze[newY][newX + 1] != '#') // Right
                newX++;

            ghosts[i].pos.x = newX;
            ghosts[i].pos.y = newY;
        }
    }
}

void movePacman(int dx, int dy) {
    int newX = pacman.x + dx;
    int newY = pacman.y + dy;

    if (maze[newY][newX] != '#') {
        pacman.x = newX;
        pacman.y = newY;

        if (maze[newY][newX] == '.') {
            score++;
            maze[newY][newX] = ' '; // Collect dot
        }

        for (int i = 0; i < GHOSTS; i++) {
            if (ghosts[i].alive && ghosts[i].pos.x == pacman.x && ghosts[i].pos.y == pacman.y) {
                gameRunning = 0; // Pacman caught by ghost
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initscr(); // Start curses mode
    noecho(); // Don't echo keystrokes
    cbreak(); // Disable line buffering
    keypad(stdscr, TRUE); // Enable special keys

    initialize();

    while (gameRunning) {
        draw();
        moveGhosts();

        int ch = getch();
        switch (ch) {
            case KEY_UP:    movePacman(0, -1); break;
            case KEY_DOWN:  movePacman(0, 1); break;
            case KEY_LEFT:  movePacman(-1, 0); break;
            case KEY_RIGHT: movePacman(1, 0); break;
            case 'q': gameRunning = 0; break; // Quit
        }
    }

    endwin(); // End curses mode
    printf("Game Over! Your score: %d\n", score);
    return 0;
}