//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define GHOST 'G'
#define WALL '#'
#define EMPTY ' '

typedef struct {
    int x;
    int y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Ghost;

typedef struct {
    Position pos;
    int score;
} Pacman;

void initBoard(char board[HEIGHT][WIDTH]) {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = WALL;
            } else {
                board[i][j] = EMPTY;
            }
        }
    }
}

void drawBoard(char board[HEIGHT][WIDTH], Pacman *pacman, Ghost *ghost) {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == pacman->pos.y && j == pacman->pos.x) {
                mvprintw(i, j, "%c", PACMAN);
            } else if (i == ghost->pos.y && j == ghost->pos.x) {
                mvprintw(i, j, "%c", GHOST);
            } else {
                mvprintw(i, j, "%c", board[i][j]);
            }
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", pacman->score);
    refresh();
}

int canMove(char board[HEIGHT][WIDTH], int x, int y) {
    return board[y][x] != WALL;
}

void moveGhost(Ghost *ghost) {
    int direction = rand() % 4;
    switch (direction) {
        case 0: // Move up
            ghost->pos.y--;
            break;
        case 1: // Move down
            ghost->pos.y++;
            break;
        case 2: // Move left
            ghost->pos.x--;
            break;
        case 3: // Move right
            ghost->pos.x++;
            break;
    }
}

void updateGame(Pacman *pacman, Ghost *ghost, char board[HEIGHT][WIDTH]) {
    if (pacman->pos.x == ghost->pos.x && pacman->pos.y == ghost->pos.y) {
        ghost->alive = 0; // Pacman encounters ghost
    }
}

int main() {
    char board[HEIGHT][WIDTH];
    Pacman pacman = {{1, 1}, 0};
    Ghost ghost = {{WIDTH - 2, HEIGHT - 2}, 1};

    srand(time(NULL));
    initscr();
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);

    initBoard(board);
    while (ghost.alive) {
        drawBoard(board, &pacman, &ghost);
        int ch = getch();
        switch (ch) {
            case KEY_UP:
                if (canMove(board, pacman.pos.x, pacman.pos.y - 1))
                    pacman.pos.y--;
                break;
            case KEY_DOWN:
                if (canMove(board, pacman.pos.x, pacman.pos.y + 1))
                    pacman.pos.y++;
                break;
            case KEY_LEFT:
                if (canMove(board, pacman.pos.x - 1, pacman.pos.y))
                    pacman.pos.x--;
                break;
            case KEY_RIGHT:
                if (canMove(board, pacman.pos.x + 1, pacman.pos.y))
                    pacman.pos.x++;
                break;
        }
        updateGame(&pacman, &ghost, board);
        moveGhost(&ghost);
        usleep(100000);
    }

    mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
    mvprintw(HEIGHT / 2 + 1, WIDTH / 2 - 5, "Final Score: %d", pacman.score);
    refresh();
    getch();
    endwin();

    return 0;
}