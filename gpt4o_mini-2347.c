//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10
#define NUM_GHOSTS 3

typedef struct {
    int x, y;
} Entity;

Entity pacman, ghosts[NUM_GHOSTS];
int score = 0;

void init_game() {
    pacman.x = 1;
    pacman.y = 1;
    
    for (int i = 0; i < NUM_GHOSTS; i++) {
        ghosts[i].x = rand() % (WIDTH - 2) + 1;
        ghosts[i].y = rand() % (HEIGHT - 2) + 1;
    }
}

void draw_board() {
    clear();
    for (int i = 0; i < WIDTH; i++) {
        mvprintw(0, i, "#");
        mvprintw(HEIGHT, i, "#");
    }
    for (int i = 0; i <= HEIGHT; i++) {
        mvprintw(i, 0, "#");
        mvprintw(i, WIDTH, "#");
    }
    
    mvprintw(pacman.y, pacman.x, "P");
    for (int i = 0; i < NUM_GHOSTS; i++) {
        mvprintw(ghosts[i].y, ghosts[i].x, "G");
    }
    
    mvprintw(HEIGHT + 1, 0, "Score: %d", score);
    refresh();
}

void move_pacman(int dx, int dy) {
    if (pacman.x + dx > 0 && pacman.x + dx < WIDTH) {
        pacman.x += dx;
    }
    if (pacman.y + dy > 0 && pacman.y + dy < HEIGHT) {
        pacman.y += dy;
    }
}

void move_ghosts() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        if (ghosts[i].x < pacman.x) {
            ghosts[i].x++;
        } else if (ghosts[i].x > pacman.x) {
            ghosts[i].x--;
        }
        if (ghosts[i].y < pacman.y) {
            ghosts[i].y++;
        } else if (ghosts[i].y > pacman.y) {
            ghosts[i].y--;
        }
    }
}

int check_collision() {
    for (int i = 0; i < NUM_GHOSTS; i++) {
        if (ghosts[i].x == pacman.x && ghosts[i].y == pacman.y) {
            return 1;
        }
    }
    return 0;
}

int main() {
    srand(time(NULL));
    
    initscr();
    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    timeout(100);  // Non-blocking input

    init_game();
    while (1) {
        draw_board();
        int ch = getch();

        switch (ch) {
            case KEY_UP:
                move_pacman(0, -1);
                break;
            case KEY_DOWN:
                move_pacman(0, 1);
                break;
            case KEY_LEFT:
                move_pacman(-1, 0);
                break;
            case KEY_RIGHT:
                move_pacman(1, 0);
                break;
            case 'q':
                endwin();
                return 0;
        }

        move_ghosts();
        if (check_collision()) {
            mvprintw(HEIGHT + 3, 0, "Game Over! Your score: %d", score);
            refresh();
            sleep(2);
            break;
        }

        score++;
    }

    endwin();
    return 0;
}