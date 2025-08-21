//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 5

typedef struct {
    int x, y;
    int alive;
} Alien;

typedef struct {
    int x, y;
    int alive;
} Player;

void initializeAliens(Alien aliens[]) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x = i * 6 + 1;  // Spacing out aliens
        aliens[i].y = 2;
        aliens[i].alive = 1;
    }
}

void drawAliens(Alien aliens[]) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive) {
            mvprintw(aliens[i].y, aliens[i].x, "A");
        }
    }
}

void drawPlayer(Player player) {
    mvprintw(player.y, player.x, "V");
}

int checkCollision(Player player, Alien aliens[]) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive && player.x == aliens[i].x && player.y == aliens[i].y) {
            return 1;  // Collision detected
        }
    }
    return 0;  // No collision
}

void updateAliens(Alien aliens[]) {
    for (int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].alive = 0; // Mark as dead if they go off the screen
            }
        }
    }
}

int main() {
    initscr();              // Initialize ncurses
    noecho();               // Don't echo characters typed
    cbreak();               // Disable line buffering
    keypad(stdscr, TRUE);   // Enable special keys
    curs_set(0);            // Hide the cursor
    timeout(100);           // Non-blocking input with 100ms timeout

    Player player = {WIDTH / 2, HEIGHT - 1, 1};
    Alien aliens[ALIEN_COUNT];
    
    initializeAliens(aliens);

    while (1) {
        clear();  // Clear the screen
        drawAliens(aliens);
        drawPlayer(player);
        
        // Check for collision
        if (checkCollision(player, aliens)) {
            break;  // End game on collision
        }
        
        refresh();  // Render the frame
        int ch = getch();  // Get user input
        switch (ch) {
            case 'a':  // Move left
                if (player.x > 0) player.x--;
                break;
            case 'd':  // Move right
                if (player.x < WIDTH - 1) player.x++;
                break;
            case 'q':  // Quit
                endwin();
                return 0;
        }

        updateAliens(aliens);  // Move aliens down
    }

    clear();
    mvprintw(HEIGHT / 2, (WIDTH / 2) - 6, "Game Over!");
    refresh();
    sleep(2);               // Pause before exiting
    endwin();              // End ncurses mode

    return 0;
}