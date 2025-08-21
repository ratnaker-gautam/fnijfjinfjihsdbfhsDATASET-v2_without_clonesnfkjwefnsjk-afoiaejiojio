//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <ctype.h>
#include <time.h>

#define WIDTH 40
#define HEIGHT 20
#define NUM_ENEMIES 5

typedef struct {
    int x, y;
    char ch;
} Entity;

Entity player;
Entity enemies[NUM_ENEMIES];
int score = 0;

void init() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 1;
    player.ch = 'A'; // A strange bird-like character

    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % (HEIGHT / 2);
        enemies[i].ch = 'E'; // E for extraterrestrial
    }
}

void draw() {
    clear();
    mvprintw(player.y, player.x, "%c", player.ch);
    for (int i = 0; i < NUM_ENEMIES; i++) {
        mvprintw(enemies[i].y, enemies[i].x, "%c", enemies[i].ch);
    }
    mvprintw(0, 0, "Score: %d", score);
    refresh();
}

void move_player(int dx) {
    if (player.x + dx >= 0 && player.x + dx < WIDTH) {
        player.x += dx;
    }
}

void move_enemies() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        enemies[i].y += 1;
        if (enemies[i].y >= HEIGHT) {
            enemies[i].y = 0;
            enemies[i].x = rand() % WIDTH; // Reset enemy position
        }
    }
}

void check_collisions() {
    for (int i = 0; i < NUM_ENEMIES; i++) {
        if (enemies[i].y == player.y && enemies[i].x == player.x) {
            player.ch = 'X';  // Sadness descends, player is struck
            errmsg("Alas! The intergalactic havoc has pierced your soul.");
        }
    }
}

void errmsg(char *msg) {
    mvprintw(HEIGHT / 2, (WIDTH - strlen(msg)) / 2, "%s", msg);
    refresh();
    sleep(2);
    init(); // Reset game after collision
}

int main() {
    srand(time(0));
    initscr();
    noecho();
    curs_set(FALSE);
    keypad(stdscr, TRUE);
    timeout(100); // Delay between frames
    init();

    while (1) {
        int ch = getch();
        if (ch == 'q') break;     // Quit on 'q'
        else if (ch == KEY_LEFT) move_player(-1);
        else if (ch == KEY_RIGHT) move_player(1);

        move_enemies();
        check_collisions();
        draw();
        usleep(50000);
    }

    endwin();
    printf("Final Score: %d\n", score);
    return 0;
}