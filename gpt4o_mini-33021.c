//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_INVADERS 10

typedef struct {
    int x, y;
    int alive;
} Invader;

typedef struct {
    int x, y;
} Ship;

Invader invaders[MAX_INVADERS];
Ship ship;

void init_game() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = i * 2;
        invaders[i].y = 0;
        invaders[i].alive = 1;
    }
    ship.x = WIDTH / 2;
    ship.y = HEIGHT - 1;
}

void draw() {
    clear();
    // Draw the invaders
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].alive) {
            mvprintw(invaders[i].y, invaders[i].x, "X");
        }
    }
    // Draw the ship
    mvprintw(ship.y, ship.x, "A");
    refresh();
}

void move_invaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].alive) {
            invaders[i].y++;
            if (invaders[i].y >= HEIGHT) {
                invaders[i].alive = 0; // Invader goes off screen
            }
        }
    }
}

void shoot() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].alive && invaders[i].y == ship.y - 1 && invaders[i].x == ship.x) {
            invaders[i].alive = 0;
        }
    }
}

void handle_input(int ch) {
    switch(ch) {
        case 'a':
            if (ship.x > 0) ship.x--;
            break;
        case 'd':
            if (ship.x < WIDTH - 1) ship.x++;
            break;
        case ' ':
            shoot();
            break;
        case 'q':
            endwin();
            exit(0); // Quit the game
    }
}

int main() {
    initscr(); // Start ncurses
    noecho(); // Don't echo input
    cbreak(); // Line buffering disabled
    keypad(stdscr, TRUE); // Enable function and arrow keys
    timeout(100); // Timeout for getch

    init_game();

    while (1) {
        draw(); // Render game state
        move_invaders(); // Move invaders down
        int ch = getch(); // Get user input
        handle_input(ch);
        
        // Delay to control game speed
        usleep(100000);
    }

    endwin(); // End ncurses
    return 0;
}