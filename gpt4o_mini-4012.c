//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: surprised
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define MAX_GHOSTS 5

typedef struct {
    int x, y;
} Position;

typedef struct {
    Position pos;
    int alive;
} Ghost;

typedef struct {
    Position pos;
    int score;
} Player;

void init();
void draw(Player player, Ghost ghosts[], int ghost_count);
void move_ghosts(Ghost ghosts[], int ghost_count);
void input(Player *player);
int collision(Player player, Ghost ghosts[], int ghost_count);

int main() {
    Player player = {{1, 1}, 0};
    Ghost ghosts[MAX_GHOSTS];
    srand(time(NULL));
    
    for (int i = 0; i < MAX_GHOSTS; i++) {
        ghosts[i].pos.x = rand() % (WIDTH - 2) + 1;
        ghosts[i].pos.y = rand() % (HEIGHT - 2) + 1;
        ghosts[i].alive = 1;
    }
    
    init();
    
    while (1) {
        draw(player, ghosts, MAX_GHOSTS);
        move_ghosts(ghosts, MAX_GHOSTS);
        input(&player);
        
        if (collision(player, ghosts, MAX_GHOSTS)) {
            endwin();
            printf("Game Over! Your score: %d\n", player.score);
            return 0;
        }
        
        usleep(100000); // Sleep for 100ms
        player.score++;
    }
    
    endwin();
    return 0;
}

void init() {
    initscr();
    timeout(100);
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '#');
        mvaddch(HEIGHT - 1, i, '#');
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, '#');
        mvaddch(i, WIDTH - 1, '#');
    }
}

void draw(Player player, Ghost ghosts[], int ghost_count) {
    clear();
    for (int i = 0; i < WIDTH; i++) {
        mvaddch(0, i, '#');
        mvaddch(HEIGHT - 1, i, '#');
    }
    for (int i = 0; i < HEIGHT; i++) {
        mvaddch(i, 0, '#');
        mvaddch(i, WIDTH - 1, '#');
    }
    
    mvaddch(player.pos.y, player.pos.x, 'P'); // Draw the player
    for (int i = 0; i < ghost_count; i++) {
        if (ghosts[i].alive) {
            mvaddch(ghosts[i].pos.y, ghosts[i].pos.x, 'G'); // Draw the ghosts
        }
    }
    mvprintw(HEIGHT, 0, "Score: %d", player.score);
    refresh();
}

void move_ghosts(Ghost ghosts[], int ghost_count) {
    for (int i = 0; i < ghost_count; i++) {
        if (ghosts[i].alive) {
            int move = rand() % 4;
            switch (move) {
                case 0: // Up
                    if (ghosts[i].pos.y > 1)
                        ghosts[i].pos.y--;
                    break;
                case 1: // Down
                    if (ghosts[i].pos.y < HEIGHT - 2)
                        ghosts[i].pos.y++;
                    break;
                case 2: // Left
                    if (ghosts[i].pos.x > 1)
                        ghosts[i].pos.x--;
                    break;
                case 3: // Right
                    if (ghosts[i].pos.x < WIDTH - 2)
                        ghosts[i].pos.x++;
                    break;
            }
        }
    }
}

void input(Player *player) {
    int ch = getch();
    switch (ch) {
        case KEY_UP:
            if (player->pos.y > 1) player->pos.y--;
            break;
        case KEY_DOWN:
            if (player->pos.y < HEIGHT - 2) player->pos.y++;
            break;
        case KEY_LEFT:
            if (player->pos.x > 1) player->pos.x--;
            break;
        case KEY_RIGHT:
            if (player->pos.x < WIDTH - 2) player->pos.x++;
            break;
        case 'q':
            endwin();
            exit(0);
    }
}

int collision(Player player, Ghost ghosts[], int ghost_count) {
    for (int i = 0; i < ghost_count; i++) {
        if (ghosts[i].alive && ghosts[i].pos.x == player.pos.x && ghosts[i].pos.y == player.pos.y) {
            return 1; // Collision detected
        }
    }
    return 0; // No collision
}