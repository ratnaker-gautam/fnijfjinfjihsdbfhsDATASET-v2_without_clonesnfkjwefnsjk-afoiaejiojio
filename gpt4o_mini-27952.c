//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 10
#define PACMAN 'P'
#define FOOD '.'
#define WALL '#'
#define EMPTY ' '

char board[HEIGHT][WIDTH];
int pacmanX, pacmanY;
int score;

void initBoard() {
    // Initialize the game board with walls, food and empty spaces
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            if (i == 0 || i == HEIGHT - 1 || j == 0 || j == WIDTH - 1) {
                board[i][j] = WALL;  // wall borders
            } else {
                board[i][j] = (rand() % 5 == 0) ? FOOD : EMPTY; // some food randomly
            }
        }
    }
    pacmanX = HEIGHT / 2; // Start Pac-Man in the middle of the board
    pacmanY = WIDTH / 2;
    board[pacmanX][pacmanY] = PACMAN; // Place Pac-Man on the board
    score = 0;
}

void draw() {
    clear();
    for (int i = 0; i < HEIGHT; i++) {
        for (int j = 0; j < WIDTH; j++) {
            mvaddch(i, j, board[i][j]);
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", score); // Print the score
    refresh();
}

void movePacman(int dx, int dy) {
    int newX = pacmanX + dx;
    int newY = pacmanY + dy;
    if (board[newX][newY] != WALL) {
        if (board[newX][newY] == FOOD) {
            score++; // Collect food and increase score
        }
        board[pacmanX][pacmanY] = EMPTY; // Clear old position
        pacmanX = newX; // Update position
        pacmanY = newY;
        board[pacmanX][pacmanY] = PACMAN; // Place Pac-Man in new position
    }
}

int main() {
    srand(time(NULL));
    initscr(); // Start curses mode
    curs_set(0); // Hide cursor
    noecho(); // Don't echo pressed keys
    cbreak(); // Disable line buffering

    initBoard();
    while (1) {
        draw(); // Draw the board
        int ch = getch(); // Get user input
        switch(ch) {
            case 'w':
                movePacman(-1, 0); // Move up
                break;
            case 's':
                movePacman(1, 0); // Move down
                break;
            case 'a':
                movePacman(0, -1); // Move left
                break;
            case 'd':
                movePacman(0, 1); // Move right
                break;
            case 'q':
                endwin(); // End curses mode and exit
                return 0;
        }
        usleep(200000); // Slow down the game loop
    }

    endwin(); // End curses mode
    return 0;
}