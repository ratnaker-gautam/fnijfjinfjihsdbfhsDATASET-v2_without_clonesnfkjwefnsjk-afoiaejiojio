//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_ALIENS 10

typedef struct {
    int x;
    int y;
} Alien;

typedef struct {
    int x;
    int y;
} Player;

void init();
void draw(Player player, Alien aliens[], int alien_count);
void move_aliens(Alien aliens[], int alien_count, int dir);
int check_collision(Player player, Alien aliens[], int alien_count);
void cleanup();

int main() {
    srand(time(NULL));
    Player player = {WIDTH / 2, HEIGHT - 1};
    Alien aliens[MAX_ALIENS];
    int alien_count = MAX_ALIENS;
    int score = 0;

    // Initialize aliens
    for (int i = 0; i < alien_count; i++) {
        aliens[i].x = rand() % WIDTH;
        aliens[i].y = i;
    }

    init();
    
    while(1) {
        int ch = getch();
        if (ch == 'q') break; // Quit on 'q'

        if (ch == KEY_LEFT && player.x > 0) player.x--;
        if (ch == KEY_RIGHT && player.x < WIDTH - 1) player.x++;
        
        move_aliens(aliens, alien_count, 1);
        
        if (check_collision(player, aliens, alien_count)) {
            printw("Game Over! Your score: %d\n", score);
            break;
        }

        score++;
        draw(player, aliens, alien_count);
        usleep(300000); // Sleep to slow down game
    }

    cleanup();
    return 0;
}

void init() {
    initscr();            // Start curses mode
    cbreak();             // Disable line buffering
    noecho();             // Don't echo pressed keys
    keypad(stdscr, TRUE); // Enable special keys capturing
    curs_set(0);          // Hide the cursor
}

void draw(Player player, Alien aliens[], int alien_count) {
    clear(); // Clear the window

    // Draw player
    mvprintw(player.y, player.x, "A");

    // Draw aliens
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].y >= HEIGHT) continue; // Skip if outside of screen
        mvprintw(aliens[i].y, aliens[i].x, "V");
    }

    refresh(); // Refresh the window to show the new drawing
}

void move_aliens(Alien aliens[], int alien_count, int dir) {
    for (int i = 0; i < alien_count; i++) {
        aliens[i].y += dir; // Move down
    }
}

int check_collision(Player player, Alien aliens[], int alien_count) {
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].y == player.y && aliens[i].x == player.x) {
            return 1; // Collision detected
        }
    }
    return 0; // No collision
}

void cleanup() {
    endwin(); // End curses mode
}