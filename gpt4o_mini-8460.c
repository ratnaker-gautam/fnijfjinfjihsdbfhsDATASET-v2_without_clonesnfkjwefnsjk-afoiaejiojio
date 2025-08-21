//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'C'
#define FOOD '.'
#define WALL '#'
#define EMPTY ' '

typedef struct {
    int x, y;
} Position;

char board[HEIGHT][WIDTH];
Position pacman;

void init_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (y == 0 || y == HEIGHT - 1 || x == 0 || x == WIDTH - 1) {
                board[y][x] = WALL;
            } else {
                board[y][x] = (rand() % 5) == 0 ? FOOD : EMPTY; // 20% chance of food
            }
        }
    }
    pacman.x = 1;
    pacman.y = 1;
}

void draw_board() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (x == pacman.x && y == pacman.y) {
                mvaddch(y, x, PACMAN);
            } else {
                mvaddch(y, x, board[y][x]);
            }
        }
    }
    refresh();
}

void move_pacman(int dx, int dy) {
    int new_x = pacman.x + dx;
    int new_y = pacman.y + dy;

    if (board[new_y][new_x] != WALL) {
        pacman.x = new_x;
        pacman.y = new_y;
        if (board[new_y][new_x] == FOOD) {
            board[new_y][new_x] = EMPTY; // Eat food
        }
    }
}

int main() {
    srand(time(NULL));
    initscr();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    timeout(100); // Non-blocking input

    init_board();
    
    while (1) {
        clear();
        draw_board();

        int ch = getch();
        switch (ch) {
            case KEY_UP:
                move_pacman(0, -1);
                break;
            case KEY_DOWN:
                move_pacman(0, 1);
                break;
            case KEY_LEFT:
                move_pacman(-1, 0);
                break;
            case KEY_RIGHT:
                move_pacman(1, 0);
                break;
            case 'q':
                endwin(); // End ncurses mode
                exit(0);
        }
    }

    endwin();
    return 0;
}