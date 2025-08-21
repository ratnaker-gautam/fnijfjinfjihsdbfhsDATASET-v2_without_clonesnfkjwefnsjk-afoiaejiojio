//LLAMA2-13B DATASET v1.0 Category: Terminal Based Game ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <unistd.h>
#include <ncurses.h>

#define WIDTH 80
#define HEIGHT 25

struct game_state {
    int x, y;
    char direction;
};

struct game_state init_game() {
    struct game_state s;
    s.x = WIDTH / 2;
    s.y = HEIGHT / 2;
    s.direction = 'N';
    return s;
}

void update_game(struct game_state s) {
    int dir_x, dir_y;

    // Update direction based on user input
    if (getch() == 'A') {
        s.direction = 'W';
    } else if (getch() == 'D') {
        s.direction = 'E';
    } else if (getch() == 'W') {
        s.direction = 'S';
    } else if (getch() == 'E') {
        s.direction = 'N';
    }

    // Update position based on direction
    switch (s.direction) {
        case 'N':
            s.y--;
            break;
        case 'S':
            s.y++;
            break;
        case 'E':
            s.x++;
            break;
        case 'W':
            s.x--;
            break;
    }

    // Check for edge collisions
    if (s.x < 0 || s.x >= WIDTH || s.y < 0 || s.y >= HEIGHT) {
        s.direction = 'S';
    }
}

void draw_game(struct game_state s) {
    char ch = ' ';

    // Draw game board
    for (int i = 0; i < WIDTH; i++) {
        for (int j = 0; j < HEIGHT; j++) {
            if (i == s.x && j == s.y) {
                ch = 'O';
            } else {
                ch = ' ';
            }
            printw("%c", ch);
        }
    }

    // Draw direction arrow
    if (s.direction == 'N') {
        printw("  ");
    } else if (s.direction == 'S') {
        printw("  ");
    } else if (s.direction == 'E') {
        printw("└");
    } else if (s.direction == 'W') {
        printw("┌");
    }
}

int main() {
    struct game_state s = init_game();

    while (1) {
        update_game(s);
        draw_game(s);
        if (getch() == '\n') {
            break;
        }
    }

    return 0;
}