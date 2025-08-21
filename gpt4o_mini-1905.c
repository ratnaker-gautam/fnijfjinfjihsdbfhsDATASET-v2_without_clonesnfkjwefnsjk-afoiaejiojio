//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: beginner-friendly
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_DIGITS 3
#define INITIAL_LEVEL 1

typedef struct {
    int x, y;
} Player;

typedef struct {
    int x, y;
} Food;

Player player;
Food food;
int score = 0;
int level = INITIAL_LEVEL;

void setup() {
    player.x = 1;
    player.y = 1;
    food.x = rand() % (WIDTH - 2) + 1;
    food.y = rand() % (HEIGHT - 2) + 1;    
}

void draw() {
    clear();
    for (int i = 0; i < WIDTH + 2; i++) {
        mvaddch(0, i, '#');
        mvaddch(HEIGHT + 1, i, '#');
    }
    for (int i = 0; i < HEIGHT + 2; i++) {
        mvaddch(i, 0, '#');
        mvaddch(i, WIDTH + 1, '#');
    }

    mvaddch(player.y, player.x, 'P');
    mvaddch(food.y, food.x, 'F');
    mvprintw(HEIGHT + 1, 1, "Score: %d Level: %d", score, level);

    refresh();
}

void input() {
    keypad(stdscr, TRUE);
    timeout(100);
    int c = getch();
    switch (c) {
    case KEY_UP:
        if (player.y > 1) player.y--;
        break;
    case KEY_DOWN:
        if (player.y < HEIGHT) player.y++;
        break;
    case KEY_LEFT:
        if (player.x > 1) player.x--;
        break;
    case KEY_RIGHT:
        if (player.x < WIDTH) player.x++;
        break;
    case 'q':
        endwin();
        exit(0);
    }
}

void check_collision() {
    if (player.x == food.x && player.y == food.y) {
        score += 10;
        food.x = rand() % (WIDTH - 2) + 1;
        food.y = rand() % (HEIGHT - 2) + 1;
    }
}

void level_up() {
    if (score >= level * 50) {
        level++;
        food.x = rand() % (WIDTH - 2) + 1;
        food.y = rand() % (HEIGHT - 2) + 1;
    }
}

int main() {
    initscr();
    noecho();
    cbreak();
    srand(time(NULL));

    setup();
    
    while (1) {
        draw();
        input();
        check_collision();
        level_up();
        usleep(100000); // Slow down the loop for visibility
    }

    endwin();
    return 0;
}