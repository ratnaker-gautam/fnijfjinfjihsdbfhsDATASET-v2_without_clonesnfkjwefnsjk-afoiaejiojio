//GPT-4o-mini DATASET v1.0 Category: Pac-Man Game Clone ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <ncurses.h>
#include <unistd.h>

#define WIDTH 20
#define HEIGHT 10

char arena[HEIGHT][WIDTH + 1] = {
    "###################",
    "#.................#",
    "#.#####.########.#.#",
    "#.................#",
    "#.###.#####.#####.#",
    "#.................#",
    "#.#####.########.#.#",
    "#.................#",
    "###################",
};

int pacman_x = 1, pacman_y = 1;
int score = 0;
int game_over = 0;

void draw_arena() {
    clear();
    for (int y = 0; y < HEIGHT; y++) {
        printw("%s\n", arena[y]);
    }
    printw("Score: %d\n", score);
}

void move_pacman(int dy, int dx) {
    int new_x = pacman_x + dx;
    int new_y = pacman_y + dy;

    if (arena[new_y][new_x] == '#') return;  // wall collision
    if (arena[new_y][new_x] == '.') {
        score += 10;
        arena[new_y][new_x] = ' ';  // consume pellet
    }

    pacman_x = new_x;
    pacman_y = new_y;
}

void spawn_pellets() {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            if (arena[y][x] == ' ' && rand() % 10 < 3) {
                arena[y][x] = '.';
            }
        }
    }
}

int main() {
    srand(time(NULL));
    initscr();            
    noecho();            
    keypad(stdscr, TRUE);
    curs_set(0);         
    timeout(100);        

    spawn_pellets();

    while (!game_over) {
        draw_arena();
        mvaddch(pacman_y, pacman_x, 'P');

        int ch = getch();
        switch (ch) {
            case KEY_UP:    move_pacman(-1, 0); break;
            case KEY_DOWN:  move_pacman(1, 0); break;
            case KEY_LEFT:  move_pacman(0, -1); break;
            case KEY_RIGHT: move_pacman(0, 1); break;
            case 'q':       game_over = 1; break;
            default:        break;
        }

        spawn_pellets();
    }

    endwin(); // end ncurses mode
    printf("Game Over! Your score was: %d\n", score);
    return 0;
}