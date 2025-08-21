//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>
#include <time.h>

#define WIDTH 20
#define HEIGHT 10
#define GHOSTS 2
#define DOTS 10

typedef struct {
    int x, y;
} Position;

Position pacman;
Position ghosts[GHOSTS];
Position dots[DOTS];
int score = 0;

void initialize();
void draw();
void update();
void handle_input();
int collide(Position a, Position b);
void spawn_dots();
void display_score();
void game_over();

int main() {
    srand(time(NULL));
    initialize();

    while (1) {
        clear();
        draw();
        handle_input();
        update();
        if (collide(pacman, ghosts[0]) || collide(pacman, ghosts[1])) {
            game_over();
            break;
        }
        usleep(100000);
    }

    endwin();
    return 0;
}

void initialize() {
    initscr();
    noecho();
    cbreak();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);
    
    pacman.x = 1;
    pacman.y = 1;

    ghosts[0].x = 15;
    ghosts[0].y = 5;
    ghosts[1].x = 1;
    ghosts[1].y = 8;

    spawn_dots();
}

void draw() {
    mvaddch(pacman.y, pacman.x, 'P');

    for (int i = 0; i < GHOSTS; i++) {
        mvaddch(ghosts[i].y, ghosts[i].x, 'G');
    }

    for (int i = 0; i < DOTS; i++) {
        mvaddch(dots[i].y, dots[i].x, '.');
    }

    display_score();
}

void update() {
    for (int i = 0; i < GHOSTS; i++) {
        if (ghosts[i].x > pacman.x)
            ghosts[i].x--;
        else if (ghosts[i].x < pacman.x)
            ghosts[i].x++;

        if (ghosts[i].y > pacman.y)
            ghosts[i].y--;
        else if (ghosts[i].y < pacman.y)
            ghosts[i].y++;
    }

    for (int i = 0; i < DOTS; i++) {
        if (collide(pacman, dots[i])) {
            score++;
            dots[i].x = -1; // Mark dot as collected
            dots[i].y = -1; // Mark dot as collected
        }
    }
}

void handle_input() {
    int ch = getch();
    switch(ch) {
        case KEY_UP:
            if (pacman.y > 0) pacman.y--;
            break;
        case KEY_DOWN:
            if (pacman.y < HEIGHT - 1) pacman.y++;
            break;
        case KEY_LEFT:
            if (pacman.x > 0) pacman.x--;
            break;
        case KEY_RIGHT:
            if (pacman.x < WIDTH - 1) pacman.x++;
            break;
    }
}

int collide(Position a, Position b) {
    return (a.x == b.x && a.y == b.y) || (a.x == -1 && a.y == -1);
}

void spawn_dots() {
    for (int i = 0; i < DOTS; i++) {
        int x, y;
        do {
            x = rand() % WIDTH;
            y = rand() % HEIGHT;
        } while (collide((Position){x, y}, pacman) || collide((Position){x, y}, ghosts[0]) || collide((Position){x, y}, ghosts[1]));
        
        dots[i].x = x;
        dots[i].y = y;
    }
}

void display_score() {
    mvprintw(0, 0, "Score: %d", score);
}

void game_over() {
    clear();
    mvprintw(HEIGHT / 2, (WIDTH - 10) / 2, "Game Over!");
    mvprintw(HEIGHT / 2 + 1, (WIDTH - 10) / 2, "Score: %d", score);
    refresh();
    sleep(2);
}