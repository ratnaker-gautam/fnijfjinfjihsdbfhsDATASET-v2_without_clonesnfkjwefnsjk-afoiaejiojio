//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define DOTS 10

typedef struct {
    int x;
    int y;
} Player;

char board[HEIGHT][WIDTH];
Player player;

void initialize_board() {
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = '#'; // Wall
            } else {
                board[i][j] = '.'; // Dot
            }
        }
    }

    // Create some dots
    for (int i = 0; i < DOTS; i++) {
        int x = rand() % (WIDTH - 2) + 1;
        int y = rand() % (HEIGHT - 2) + 1;
        if (board[y][x] == '.') {
            board[y][x] = '*'; // Dots
        }
    }

    player.x = 1;
    player.y = 1;
    board[player.y][player.x] = 'P'; // Player starting position
}

void draw_board() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, board[i][j]);
        }
    }
    refresh();
}

void move_player(int dx, int dy) {
    int new_x = player.x + dx;
    int new_y = player.y + dy;

    if (board[new_y][new_x] != '#') {
        board[player.y][player.x] = '.'; // Leave a dot behind
        player.x = new_x;
        player.y = new_y;
        if (board[player.y][player.x] == '*') {
            board[player.y][player.x] = '.'; // Collect dot
        }
        board[player.y][player.x] = 'P'; // Update player position
    }
}

int main() {
    // Initialize random seed
    srand(time(NULL));

    // Setup ncurses
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100); // Non-blocking input

    initialize_board();
    draw_board();

    int ch;
    while (1) {
        ch = getch();
        if (ch == 'q') {
            break; // Exit the game
        }
        switch (ch) {
            case KEY_UP:
                move_player(0, -1);
                break;
            case KEY_DOWN:
                move_player(0, 1);
                break;
            case KEY_LEFT:
                move_player(-1, 0);
                break;
            case KEY_RIGHT:
                move_player(1, 0);
                break;
        }
        draw_board();
    }

    // End ncurses mode
    endwin();
    return 0;
}