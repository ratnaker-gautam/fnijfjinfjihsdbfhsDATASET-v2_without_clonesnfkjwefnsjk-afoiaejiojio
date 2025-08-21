//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <ncurses.h>
#include <time.h>
#include <stdbool.h>

#define WIDTH 40
#define HEIGHT 20
#define MAX_INVADERS 20

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point position;
    bool alive;
} Invader;

typedef struct {
    Point position;
    bool alive;
} Player;

void draw_borders() {
    for (int i = 0; i < WIDTH + 2; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT + 1, i, "#");
    }
    for (int i = 0; i < HEIGHT + 2; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH + 1, "#");
    }
}

void initialize_game(Player *player, Invader invaders[], int *invader_count) {
    player->position.x = WIDTH / 2;
    player->position.y = HEIGHT - 1;
    player->alive = true;
    *invader_count = MAX_INVADERS;

    for (int i = 0; i < MAX_INVADERS; i++) {
        invaders[i].position.x = (i % 10) * 3 + 1;
        invaders[i].position.y = (i / 10) + 1;
        invaders[i].alive = true;
    }
}

void draw_player(Player *player) {
    mvprintw(player->position.y, player->position.x, "A");
}

void draw_invaders(Invader invaders[], int invader_count) {
    for (int i = 0; i < invader_count; i++) {
        if (invaders[i].alive) {
            mvprintw(invaders[i].position.y, invaders[i].position.x, "V");
        }
    }
}

void clear_player(Player *player) {
    mvprintw(player->position.y, player->position.x, " ");
}

void clear_invaders(Invader invaders[], int invader_count) {
    for (int i = 0; i < invader_count; i++) {
        if (invaders[i].alive) {
            mvprintw(invaders[i].position.y, invaders[i].position.x, " ");
        }
    }
}

void handle_input(Player *player) {
    int ch = getch();
    
    if (ch == KEY_LEFT && player->position.x > 1) {
        clear_player(player);
        player->position.x--;
    } else if (ch == KEY_RIGHT && player->position.x < WIDTH - 1) {
        clear_player(player);
        player->position.x++;
    }
}

void move_invaders(Invader invaders[], int invader_count) {
    for (int i = 0; i < invader_count; i++) {
        if (invaders[i].alive) {
            invaders[i].position.y++;
        }
    }
}

void shoot(Player *player, Invader invaders[], int invader_count) {
    for (int i = 0; i < invader_count; i++) {
        if (invaders[i].alive && invaders[i].position.x == player->position.x && invaders[i].position.y == player->position.y - 1) {
            invaders[i].alive = false;
        }
    }
}

int main() {
    Player player;
    Invader invaders[MAX_INVADERS];
    int invader_count;
    
    initscr();
    noecho();
    keypad(stdscr, TRUE);
    curs_set(FALSE);
    timeout(100);

    initialize_game(&player, invaders, &invader_count);
    srand(time(NULL));

    while (player.alive) {
        clear();
        draw_borders();
        draw_player(&player);
        draw_invaders(invaders, invader_count);
        refresh();

        handle_input(&player);
        shoot(&player, invaders, invader_count);
        move_invaders(invaders, invader_count);

        // Check game over conditions
        for (int i = 0; i < invader_count; i++) {
            if (invaders[i].alive && invaders[i].position.y >= HEIGHT) {
                player.alive = false;
                break;
            }
        }

        usleep(200000); // Sleep for 0.2 seconds
    }

    endwin();
    printf("Game Over!\n");
    return 0;
}