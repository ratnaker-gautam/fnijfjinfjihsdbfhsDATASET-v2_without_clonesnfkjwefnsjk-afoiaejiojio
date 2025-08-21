//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

char board[HEIGHT][WIDTH + 1] = {
    "+------------------+",
    "|  * * * * * * *  |",
    "|  *              *|",
    "|  *  ##########  *|",
    "|  *              *|",
    "|  * * * * * * *  |",
    "|                  |",
    "|  * * * * * * *  |",
    "|  *              *|",
    "+------------------+"
};

int pacX, pacY, score = 0, alive = 1;

void initialize_game() {
    pacX = 1;
    pacY = 1;
    score = 0;
    alive = 1;
}

void draw_board() {
    for (int i = 0; i < HEIGHT; i++) {
        mvprintw(i, 0, board[i]);
    }
}

void move_pacman(int dx, int dy) {
    int newX = pacX + dx;
    int newY = pacY + dy;

    if (board[newY][newX] == '*') {
        score++;
        board[newY][newX] = ' '; // Remove the pellet
    }
    
    if (newY < HEIGHT - 1 && newY > 0 && newX < WIDTH - 1 && newX > 0) {
        pacX = newX;
        pacY = newY;
    }
}

void display_score() {
    mvprintw(HEIGHT + 1, 0, "Score: %d", score);
}

int main() {
    char ch;
    initscr(); // Start the ncurses mode
    noecho(); // Prevent key inputs from being echoed
    cbreak(); // Enable immediate input

    initialize_game();

    while (alive) {
        clear(); // Clear the screen
        draw_board();
        mvprintw(pacY, pacX, "C"); // Draw Pac-Man

        display_score();
        refresh(); // Refresh display

        ch = getch(); // Get user input

        switch (ch) {
            case 'w': move_pacman(0, -1); break; // Up
            case 's': move_pacman(0, 1); break; // Down
            case 'a': move_pacman(-1, 0); break; // Left
            case 'd': move_pacman(1, 0); break; // Right
            case 'q': alive = 0; break; // Quit
            default: break;
        }

        usleep(100000); // Sleep for a short time to slow down the game
    }

    endwin(); // End ncurses mode
    printf("Final Score: %d\n", score);
    return 0;
}