//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define ALIEN_COUNT 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Alien;

void initialize_game(Player *player, Alien aliens[]) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;

    for(int i = 0; i < ALIEN_COUNT; i++) {
        aliens[i].x = i * 7 + 2; // Spread out aliens
        aliens[i].y = 1;
        aliens[i].alive = 1;
    }
}

void draw_player(Player player) {
    mvprintw(player.y, player.x, "A"); // Draw the player
}

void draw_aliens(Alien aliens[]) {
    for(int i = 0; i < ALIEN_COUNT; i++) {
        if(aliens[i].alive) {
            mvprintw(aliens[i].y, aliens[i].x, "V"); // Draw the alien
        }
    }
}

void update_aliens(Alien aliens[]) {
    for(int i = 0; i < ALIEN_COUNT; i++) {
        if (aliens[i].alive) {
            aliens[i].y++; // Move alien down
            if (aliens[i].y >= HEIGHT) {
                aliens[i].alive = 0; // Marks alien as dead if it reaches bottom
            }
        }
    }
}

void clear_screen() {
    clear();
}

void game_over() {
    mvprintw(HEIGHT / 2, WIDTH / 4, "Game Over!");
    refresh();
    sleep(2);
}

int main() {
    Player player;
    Alien aliens[ALIEN_COUNT];
    char ch;

    initscr();                // Start curses mode
    cbreak();                 // Disable line buffering
    noecho();                 // Don't echo pressed keys
    keypad(stdscr, TRUE);     // Enable special keys capture
    nodelay(stdscr, TRUE);    // Don't block when reading input

    initialize_game(&player, aliens);

    while(1) {
        clear_screen();
        draw_player(player);
        draw_aliens(aliens);
        
        refresh();
        
        // Check for user input
        ch = getch();
        if (ch == 'q') break; // Quit game
        if (ch == KEY_LEFT && player.x > 0) player.x--;
        if (ch == KEY_RIGHT && player.x < WIDTH - 1) player.x++;

        update_aliens(aliens);

        for(int i = 0; i < ALIEN_COUNT; i++) {
            if (aliens[i].alive && aliens[i].y == player.y && aliens[i].x == player.x) {
                game_over();
                goto exit_game; // Break out of the game if hit
            }
        }

        usleep(200000); // Control the game speed
    }

exit_game:
    endwin(); // End curses mode
    return 0;
}