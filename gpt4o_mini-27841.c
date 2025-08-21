//GPT-4o-mini DATASET v1.0 Category: Rogue-like Game with Procedural Generation ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <ncurses.h>

#define WIDTH 20
#define HEIGHT 10
#define ENEMY_COUNT 3

typedef struct {
    int x;
    int y;
} Position;

char map[HEIGHT][WIDTH];
Position player;
Position enemies[ENEMY_COUNT];

void initialize_map() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (rand() % 4 == 0) {
                map[y][x] = '#'; // Wall
            } else {
                map[y][x] = '.'; // Floor
            }
        }
    }
    map[player.y][player.x] = '@'; // Player
    for (int i = 0; i < ENEMY_COUNT; i++) {
        enemies[i].x = rand() % WIDTH;
        enemies[i].y = rand() % HEIGHT;
        while (map[enemies[i].y][enemies[i].x] != '.') {
            enemies[i].x = rand() % WIDTH;
            enemies[i].y = rand() % HEIGHT;
        }
        map[enemies[i].y][enemies[i].x] = 'E'; // Enemy
    }
}

void draw_map() {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            mvaddch(y, x, map[y][x]);
        }
    }
    refresh();
}

void move_player(int x, int y) {
    if (map[y][x] != '#' && x >= 0 && y >= 0 && x < WIDTH && y < HEIGHT) {
        map[player.y][player.x] = '.'; // Clear old position
        player.x = x;
        player.y = y;
        map[player.y][player.x] = '@'; // Set new position
    }
}

int main() {
    srand(time(NULL));
    player.x = 1;
    player.y = 1;

    initscr(); // Initialize ncurses
    noecho(); // Don't echo input
    curs_set(FALSE); // Hide the cursor
    keypad(stdscr, TRUE); // Enable special keys

    initialize_map();
    
    while (1) {
        draw_map();
        int ch = getch();
        
        if (ch == 'q') {
            break; // Quit on 'q'
        } else if (ch == KEY_UP) {
            move_player(player.x, player.y - 1);
        } else if (ch == KEY_DOWN) {
            move_player(player.x, player.y + 1);
        } else if (ch == KEY_LEFT) {
            move_player(player.x - 1, player.y);
        } else if (ch == KEY_RIGHT) {
            move_player(player.x + 1, player.y);
        }

        // Simple enemy movement towards the player
        for (int i = 0; i < ENEMY_COUNT; i++) {
            if (enemies[i].x < player.x) enemies[i].x++;
            else if (enemies[i].x > player.x) enemies[i].x--;
            if (enemies[i].y < player.y) enemies[i].y++;
            else if (enemies[i].y > player.y) enemies[i].y--;
        }
        
        // Check for enemy collision
        for (int i = 0; i < ENEMY_COUNT; i++) {
            if (enemies[i].x == player.x && enemies[i].y == player.y) {
                mvprintw(HEIGHT, 0, "You've been caught by an enemy! Game Over!");
                refresh();
                getch();
                endwin();
                return 0;
            }
            // Update enemy positions on the map
            map[enemies[i].y][enemies[i].x] = 'E';
        }
    }

    endwin(); // End ncurses
    return 0;
}