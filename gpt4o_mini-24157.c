//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: innovative
#include <ncurses.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

#define MAX_ENEMIES 10
#define GAME_WIDTH 30
#define GAME_HEIGHT 20

typedef struct {
    int x, y;
    int alive;
} Enemy;

typedef struct {
    int x, y;
} Player;

Player player;
Enemy enemies[MAX_ENEMIES];

void init() {
    initscr(); // Start ncurses mode
    noecho(); // Don't echo input
    curs_set(0); // Hide the cursor
    keypad(stdscr, TRUE); // Enable special keys
    srand(time(NULL)); // Seed random number generator

    // Initialize player
    player.x = GAME_WIDTH / 2;
    player.y = GAME_HEIGHT - 1;

    // Initialize enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        enemies[i].x = rand() % GAME_WIDTH;
        enemies[i].y = rand() % (GAME_HEIGHT / 2);
        enemies[i].alive = 1;
    }
}

void draw() {
    clear(); // Clear the screen

    // Draw player
    mvprintw(player.y, player.x, "A");

    // Draw enemies
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            mvprintw(enemies[i].y, enemies[i].x, "V");
        }
    }

    refresh(); // Update the screen
}

void update_enemies() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive) {
            enemies[i].y++;
            if (enemies[i].y >= GAME_HEIGHT) {
                enemies[i].alive = 0; // Kill the enemy if it reaches the bottom
            }
        }
    }
}

void shoot() {
    for (int i = 0; i < MAX_ENEMIES; i++) {
        if (enemies[i].alive && enemies[i].y == player.y - 1 && 
            (enemies[i].x == player.x || enemies[i].x == player.x - 1 || enemies[i].x == player.x + 1)) {
            enemies[i].alive = 0; // Destroy the enemy
            return;
        }
    }
}

void move_player(int direction) {
    player.x += direction;
    if (player.x < 0) player.x = 0; // Prevent going out of bounds
    if (player.x >= GAME_WIDTH) player.x = GAME_WIDTH - 1;
}

int main() {
    init();
    int ch;

    while (1) {
        draw(); // Draw frame
        ch = getch(); // Get user input

        if (ch == 'q') break; // Quit game
        if (ch == KEY_LEFT) move_player(-1); // Move left
        if (ch == KEY_RIGHT) move_player(1); // Move right
        if (ch == ' ') shoot(); // Shoot

        update_enemies(); // Update enemies
        usleep(100000); // Delay for a smoother movement
    }

    endwin(); // End ncurses mode
    return 0;
}