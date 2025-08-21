//GPT-4o-mini DATASET v1.0 Category: Space Invaders Game Clone ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 30
#define HEIGHT 20
#define MAX_ENEMIES 10

typedef struct {
    int x, y;
    char icon;
} Player;

typedef struct {
    int x, y;
    char icon;
} Enemy;

Player player;
Enemy enemies[MAX_ENEMIES];
int num_enemies;
int score;

void init_game() {
    player.x = WIDTH / 2;
    player.y = HEIGHT - 2;
    player.icon = '^';
    num_enemies = 5;
    score = 0;

    for(int i = 0; i < num_enemies; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % (HEIGHT / 2);
        enemies[i].icon = 'V';
    }
}

void draw_interface() {
    clear();
    mvprintw(0, 0, "Score: %d", score);
    mvprintw(player.y, player.x, "%c", player.icon);

    for(int i = 0; i < num_enemies; i++) {
        if (enemies[i].y < HEIGHT) {
            mvprintw(enemies[i].y, enemies[i].x, "%c", enemies[i].icon);
        }
    }
    refresh();
}

void move_player(int direction) {
    if(direction == 1 && player.x < WIDTH - 1) player.x++;
    if(direction == -1 && player.x > 0) player.x--;
}

void move_enemies() {
    for(int i = 0; i < num_enemies; i++) {
        enemies[i].y++;
        if(enemies[i].y >= HEIGHT) {
            enemies[i].x = rand() % WIDTH;
            enemies[i].y = rand() % (HEIGHT / 2);
            score -= 10; // lose points for enemies reaching the bottom
        }
    }
}

void check_collisions() {
    for(int i = 0; i < num_enemies; i++) {
        if (enemies[i].x == player.x && enemies[i].y == player.y) {
            mvprintw(HEIGHT / 2, WIDTH / 2 - 10, "Game Over!");
            refresh();
            sleep(2);
            init_game(); // restart the game
        }
    }
}

int main() {
    srand(time(NULL));
    initscr(); 
    cbreak();
    noecho();
    keypad(stdscr, TRUE);
    nodelay(stdscr, TRUE);
    curs_set(0);
    
    init_game();

    while(1) {
        int ch = getch();

        if(ch == 'q') break; // quit the game
        if(ch == KEY_RIGHT) move_player(1);
        if(ch == KEY_LEFT) move_player(-1);
        
        move_enemies();
        check_collisions();
        draw_interface();
        
        usleep(100000); // sleep for a while to control game speed
    }

    endwin(); // end ncurses mode
    return 0;
}