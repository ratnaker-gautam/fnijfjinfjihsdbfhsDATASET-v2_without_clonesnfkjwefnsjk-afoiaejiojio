//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ALIENS 5

typedef struct {
    int x, y;
    int alive;
} Alien;

typedef struct {
    int x, y;
    int alive;
} Player;

void init_ncurses() {
    initscr();            // Initialize the window
    noecho();             // Don't echo pressed keys
    cbreak();             // Disable line buffering
    timeout(100);         // Set getch() to be non-blocking
    keypad(stdscr, TRUE); // Enable arrow keys
}

void draw_borders() {
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '#');
        mvaddch(HEIGHT - 1, i, '#');
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, '#');
        mvaddch(i, WIDTH - 1, '#');
    }
}

void draw_alien(Alien a) {
    if (a.alive) {
        mvaddch(a.y, a.x, 'A');
    }
}

void draw_player(Player p) {
    if (p.alive) {
        mvaddch(p.y, p.x, 'P');
    }
}

void spawn_aliens(Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        aliens[i].x = rand() % (WIDTH - 2) + 1; // Avoid borders
        aliens[i].y = rand() % (HEIGHT / 2) + 1;
        aliens[i].alive = 1;
    }
}

void move_aliens(Alien aliens[]) {
    for (int i = 0; i < NUM_ALIENS; i++) {
        if (aliens[i].alive) {
            aliens[i].y += 1; // Move downwards
            if (aliens[i].y >= HEIGHT - 1) {
                aliens[i].alive = 0; // Mark as dead if it moves off the screen
            }
        }
    }
}

int main() {
    srand(time(NULL));  // Seed for random number generation
    Player player = { WIDTH / 2, HEIGHT - 2, 1 };
    Alien aliens[NUM_ALIENS];
    char input;

    init_ncurses();
    spawn_aliens(aliens);

    while (player.alive) {
        clear();
        draw_borders();
        
        // Draw players and aliens
        draw_player(player);
        for (int i = 0; i < NUM_ALIENS; i++) {
            draw_alien(aliens[i]);
        }
        
        // Refresh the screen
        refresh();
        
        // Get input
        input = getch();
        
        // Move the player based on input
        switch (input) {
            case KEY_LEFT:
                if (player.x > 1) player.x--;
                break;
            case KEY_RIGHT:
                if (player.x < WIDTH - 2) player.x++;
                break;
            case 'q':
                player.alive = 0; // Quit game
                break;
        }
        
        // Move aliens downwards
        move_aliens(aliens);
    }

    endwin(); // End ncurses
    return 0;
}