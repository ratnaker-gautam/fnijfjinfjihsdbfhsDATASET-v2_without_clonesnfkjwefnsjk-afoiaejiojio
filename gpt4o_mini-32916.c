//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define ALIEN_NUM 5

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
    int alive;
} Alien;

void setup(Player *player, Alien aliens[]) {
    player->x = WIDTH / 2;
    player->y = HEIGHT - 1;

    for (int i = 0; i < ALIEN_NUM; i++) {
        aliens[i].x = i * 5 + 5;
        aliens[i].y = 1;
        aliens[i].alive = 1;
    }
}

void draw(Player player, Alien aliens[]) {
    clear();

    mvprintw(player.y, player.x, "A"); // Player

    for (int i = 0; i < ALIEN_NUM; i++) {
        if (aliens[i].alive) {
            mvprintw(aliens[i].y, aliens[i].x, "X"); // Alien
        }
    }

    refresh();
}

void move_player(Player *player, int direction) {
    if (direction == -1 && player->x > 0) {
        player->x--;
    } else if (direction == 1 && player->x < WIDTH - 1) {
        player->x++;
    }
}

void update_aliens(Alien aliens[]) {
    for (int i = 0; i < ALIEN_NUM; i++) {
        if (aliens[i].alive) {
            aliens[i].y++;
            if (aliens[i].y >= HEIGHT) {
                aliens[i].alive = 0; // Alien falls out of bounds
            }
        }
    }
}

int check_collision(Player player, Alien aliens[]) {
    for (int i = 0; i < ALIEN_NUM; i++) {
        if (aliens[i].alive && aliens[i].x == player.x && aliens[i].y == player.y) {
            return 1; // Collision detected
        }
    }
    return 0; // No collision
}

int main() {
    Player player;
    Alien aliens[ALIEN_NUM];
    int ch;

    initscr();            // Start ncurses mode
    curs_set(0);         // Hide cursor
    noecho();            // Don't echo pressed keys
    keypad(stdscr, TRUE); // Enable special keys capturing
    nodelay(stdscr, TRUE); // Don't block on getch
    srand(time(NULL));
   
    setup(&player, aliens);

    while (1) {
        draw(player, aliens);

        ch = getch(); // Read user input

        if (ch == 'q') break; // Quit game
        if (ch == KEY_LEFT) move_player(&player, -1); // Move left
        else if (ch == KEY_RIGHT) move_player(&player, 1); // Move right

        update_aliens(aliens);

        if (check_collision(player, aliens)) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 5, "Game Over!");
            refresh();
            sleep(2);
            break; // Exit loop on collision
        }

        usleep(200000); // Control speed of the game (200 ms)
    }
    
    endwin(); // End ncurses mode
    return 0;
}