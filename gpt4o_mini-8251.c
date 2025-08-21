//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_ALIENS 10

typedef struct {
    int x, y;
} Alien;

typedef struct {
    int x, y;
} Player;

void init() {
    initscr();              // Start the ncurses mode
    cbreak();               // Disable line buffering
    noecho();               // Don't echo typed characters
    keypad(stdscr, TRUE);   // Enable special keys
    nodelay(stdscr, TRUE);  // Don't block on getch()
    curs_set(0);            // Hide the cursor
}

void draw(Player player, Alien aliens[], int alien_count) {
    clear(); // Clear the screen
    
    mvprintw(player.y, player.x, "A"); // Draw the player

    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].y > 0) { // If the alien is still visible
            mvprintw(aliens[i].y, aliens[i].x, "V"); // Draw the alien
        }
    }
    
    refresh(); // Refresh the screen
}

void update_aliens(Alien aliens[], int alien_count) {
    for (int i = 0; i < alien_count; i++) {
        if (aliens[i].y >= HEIGHT - 1) {
            aliens[i].y = -1; // Allow for respawning
        }
        if (aliens[i].y != -1) {
            aliens[i].y++; // Move the alien down
        }
    }
}

void respawn_alien(Alien *alien) {
    alien->x = rand() % WIDTH;
    alien->y = 0; // Respawn at the top
}

int main() {
    srand(time(NULL));
    
    init();

    Player player = {WIDTH / 2, HEIGHT - 1};
    Alien aliens[MAX_ALIENS];
    
    // Initialize aliens
    for (int i = 0; i < MAX_ALIENS; i++) {
        respawn_alien(&aliens[i]);
    }

    int ch;
    while (1) {
        draw(player, aliens, MAX_ALIENS);
        ch = getch();
        
        // Move player
        if (ch == KEY_LEFT && player.x > 0) {
            player.x--;
        } else if (ch == KEY_RIGHT && player.x < WIDTH - 1) {
            player.x++;
        }

        // Update alien positions
        update_aliens(aliens, MAX_ALIENS);
        
        // Respawn aliens that have moved off-screen
        for (int i = 0; i < MAX_ALIENS; i++) {
            if (aliens[i].y == -1) {
                respawn_alien(&aliens[i]);
            }
        }

        usleep(100000); // Slow down the loop
    }

    endwin(); // End ncurses mode
    return 0;
}