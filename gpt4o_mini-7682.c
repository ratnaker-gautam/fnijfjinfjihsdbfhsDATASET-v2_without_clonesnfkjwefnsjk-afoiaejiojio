//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_INVADERS 5

typedef struct {
    int x;
    int y;
} Invader;

typedef struct {
    int x;
    int y;
} Player;

void init_game(Invader invaders[], Player *player) {
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].x = i * 7 + 5;  // Spacing invaders
        invaders[i].y = 1;
    }
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;
}

void draw_invaders(Invader invaders[]) {
    for (int i = 0; i < NUM_INVADERS; i++) {
        mvprintw(invaders[i].y, invaders[i].x, "V");
    }
}

void draw_player(Player player) {
    mvprintw(player.y, player.x, "^");
}

void update_invaders(Invader invaders[]) {
    for (int i = 0; i < NUM_INVADERS; i++) {
        invaders[i].y++;
        if (invaders[i].y >= HEIGHT) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 10, "Game Over!");
            refresh();
            sleep(2);
            endwin();
            exit(0);
        }
    }
}

void move_player(Player *player, int dir) {
    player->x += dir;
    if (player->x < 0) player->x = 0;
    if (player->x >= WIDTH) player->x = WIDTH - 1;
}

int main() {
    Invader invaders[NUM_INVADERS];
    Player player;

    initscr();             // Start curses mode
    noecho();              // Don't echo input
    cbreak();              // Disable line buffering
    keypad(stdscr, TRUE);  // Enable arrow keys
    curs_set(0);           // Hide the cursor

    init_game(invaders, &player);
    
    while (1) {
        clear();            // Clear the screen

        draw_invaders(invaders);
        draw_player(player);
        
        refresh();         // Refresh the screen to show updates

        int ch = getch();  // Get user input
        if (ch == KEY_LEFT) {
            move_player(&player, -1);
        } else if (ch == KEY_RIGHT) {
            move_player(&player, 1);
        }

        update_invaders(invaders);
        
        usleep(100000);    // Sleep to slow down the game loop
    }

    endwin();             // End curses mode
    return 0;
}