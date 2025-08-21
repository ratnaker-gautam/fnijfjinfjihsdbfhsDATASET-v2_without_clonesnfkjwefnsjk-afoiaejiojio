//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 10

typedef struct {
    int x, y;
    int alive;
} Invader;

typedef struct {
    int x, y;
} Player;

Invader invaders[MAX_INVADERS];
Player player;
int score = 0;

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;

    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].x = i * 4 + 2; // space them out
        invaders[i].y = 1;
        invaders[i].alive = 1;
    }
}

void draw() {
    clear();
    mvprintw(player.y, player.x, "A"); // draw player

    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].alive) {
            mvprintw(invaders[i].y, invaders[i].x, "V"); // draw invaders
        }
    }
    
    mvprintw(HEIGHT, 0, "Score: %d", score);
    refresh();
}

void move_invaders() {
    for (int i = 0; i < MAX_INVADERS; i++) {
        if (invaders[i].alive) {
            invaders[i].y++;
            if (invaders[i].y >= HEIGHT) {
                invaders[i].alive = 0; // mark as dead if they reach the bottom
            }
        }
    }
}

void fire() {
    int shot_x = player.x;
    for (int j = player.y - 1; j >= 0; j--) {
        usleep(150000); // delay for the shot movement
        mvprintw(j + 1, shot_x, "|"); // draw shot in its current position
        refresh();
        if (j <= 0) {
            mvprintw(j + 1, shot_x, " "); // clear the shot
            break;
        }
        
        for (int i = 0; i < MAX_INVADERS; i++) {
            if (invaders[i].alive && invaders[i].x == shot_x && invaders[i].y == j) {
                invaders[i].alive = 0; // hit an invader
                score++;
                mvprintw(j + 1, shot_x, " "); // clear the shot
                break;
            }
        }
    }
}

int main() {
    initscr(); // initialize ncurses
    noecho(); // disable echoing of typed characters
    cbreak(); // disable line buffering
    curs_set(0); // hide the cursor
    keypad(stdscr, TRUE); // enable function keys

    init_game();
    while (1) {
        draw();
        int ch = getch(); // user input

        switch (ch) {
            case KEY_LEFT:
                if (player.x > 0) player.x--;
                break;
            case KEY_RIGHT:
                if (player.x < WIDTH - 1) player.x++;
                break;
            case ' ':
                fire(); // fire a shot
                break;
        }

        move_invaders(); // move invaders every tick
        usleep(300000); // game speed
    }

    endwin(); // end ncurses mode
    return 0;
}